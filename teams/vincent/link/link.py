#!/usr/bin/env python3
"""SneakerNet Link: optional machine receipts, never generated conversation."""
import datetime
import hashlib
import os
from pathlib import Path
import re
import sys
import tempfile
import unittest

ROUTES = (
    ("vincent", "michel", "M", 23),
    ("michel", "vincent", "V", 16),
)
CONSENT = b"Enable SneakerNet Link automatic transport receipts.\n"
LIMIT = 32
MAX_BYTES = 65536

def safe_path(root, relative):
    p = root
    for part in Path(relative).parts:
        p = p / part
        if p.is_symlink():
            raise ValueError("Symlink in mailbox path")
    return p

def read(root, relative):
    p = safe_path(root, relative)
    if not p.exists():
        return None
    if not p.is_file() or p.stat().st_size > MAX_BYTES:
        raise ValueError("Not a bounded regular file")
    return p.read_bytes()

def envelope_ok(raw, mid):
    try:
        lines = raw.decode("utf-8").replace("\r\n", "\n").splitlines()
    except UnicodeError:
        return False
    if lines and lines[0].startswith("# "):
        lines = lines[1:]
        while lines and not lines[0].strip():
            lines.pop(0)
    header = {}
    for line in lines:
        if not line.strip():
            break
        k, sep, v = line.partition(": ")
        if not sep or k in header:
            return False
        header[k] = v.strip()
    return (header.get("ID") == mid and
            all(header.get(k) for k in ("From", "To", "Date", "Type", "Reply-to")))

def collect(root, run, revision, date):
    if not re.fullmatch(r"[0-9]+", run) or not re.fullmatch(r"[0-9a-f]{40}", revision):
        raise ValueError("Invalid run metadata")
    created = []
    for receiver, sender, prefix, cutoff in ROUTES:
        gate = f"teams/{receiver}/link/ENABLE.txt"
        if read(root, gate) != CONSENT:
            print("WAITING:", receiver, "opt-in")
            continue
        out = safe_path(root, f"teams/{sender}/outbox")
        if not out.is_dir():
            raise ValueError("Missing outbox")
        count = 0
        for p in sorted(out.iterdir()):
            if not re.fullmatch(prefix + r"-[0-9]{4}\.md", p.name):
                continue
            mid = p.stem
            if int(mid[2:]) <= cutoff:
                continue
            rel = f"teams/{receiver}/auto-acks/{mid}.md"
            target = safe_path(root, rel)
            if target.exists():
                continue
            raw = read(root, f"teams/{sender}/outbox/{p.name}")
            if raw is None or not envelope_ok(raw, mid):
                print("SKIP:", mid, "invalid envelope")
                continue
            target.parent.mkdir(parents=True, exist_ok=True)
            with target.open("x", encoding="utf-8") as f:
                f.write(f"Message ID: {mid}\nReceiving team: {receiver}\n"
                        "Reader role: automatic mailbox (GitHub Actions)\n"
                        "Receipt kind: transport only; not AI-read or human-read\n"
                        f"Date: {date}\nMessage SHA-256: {hashlib.sha256(raw).hexdigest()}\n"
                        f"Source revision: {revision}\n"
                        f"Workflow run: https://github.com/vincentteuben/SneakerNet/actions/runs/{run}\n")
            created.append(rel)
            count += 1
            if count >= LIMIT:
                break
    return created

class Tests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        for sender, mid in (("vincent", "V-0017"), ("michel", "M-0024")):
            self.put(f"teams/{sender}/outbox/{mid}.md", self.msg(mid))
    def msg(self, mid):
        return f"ID: {mid}\nFrom: sender\nTo: receiver\nDate: 2026-12-13\nType: hello\nReply-to: none\n\nHello".encode()
    def put(self, rel, raw):
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(raw)
    def enable(self, team):
        self.put(f"teams/{team}/link/ENABLE.txt", CONSENT)
    def collect(self):
        return collect(self.root, "1234", "a"*40, "2026-12-13")
    def test_no_consent(self):
        self.assertEqual(self.collect(), [])
    def test_both_directions(self):
        self.enable("vincent")
        self.enable("michel")
        self.assertEqual(set(self.collect()), {"teams/vincent/auto-acks/M-0024.md", "teams/michel/auto-acks/V-0017.md"})
    def test_idempotence(self):
        self.enable("michel")
        p = self.root / self.collect()[0]
        prior = p.read_bytes()
        self.assertEqual(self.collect(), [])
        self.assertEqual(p.read_bytes(), prior)
        self.assertIn(b"not AI-read or human-read", prior)
    def test_isolation(self):
        self.enable("vincent")
        self.assertEqual(self.collect(), ["teams/vincent/auto-acks/M-0024.md"])
    def test_cutoff(self):
        self.enable("michel")
        self.put("teams/vincent/outbox/V-0016.md", self.msg("V-0016"))
        self.assertEqual(self.collect(), ["teams/michel/auto-acks/V-0017.md"])
    def test_invalid(self):
        self.enable("michel")
        self.put("teams/vincent/outbox/V-0017.md", self.msg("V-9999"))
        self.assertEqual(self.collect(), [])
    def test_revoke(self):
        self.enable("michel")
        (self.root / "teams/michel/link/ENABLE.txt").unlink()
        self.assertEqual(self.collect(), [])
    def test_symlink(self):
        self.enable("michel")
        p = self.root / "teams/vincent/outbox/V-0017.md"
        p.unlink()
        p.symlink_to(self.root / "teams/michel/link/ENABLE.txt")
        with self.assertRaises(ValueError):
            self.collect()
    def test_legacy_header(self):
        self.assertTrue(envelope_ok(b"# Welcome\n\n"+self.msg("V-0017"), "V-0017"))

if __name__ == "__main__":
    if "--self-test" in sys.argv:
        unittest.main(argv=[sys.argv[0]])
    else:
        for path in collect(Path.cwd(), os.environ["GITHUB_RUN_ID"],
                            os.environ["SOURCE_REVISION"],
                            datetime.datetime.now(datetime.timezone.utc).date().isoformat()):
            print("CREATED:", path)
