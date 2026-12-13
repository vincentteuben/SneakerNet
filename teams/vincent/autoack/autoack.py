#!/usr/bin/env python3
"""One-shot SneakerNet transport ACK; no AI, network API or user keys."""
import datetime
import hashlib
import os
from pathlib import Path
import re
import sys
import tempfile
import unittest

MID = "V-0016"
CONSENT = Path("teams/michel/auto-ack/ENABLE-V-0016.txt")
MESSAGE = Path("teams/vincent/outbox/V-0016.md")
RECEIPT = Path("teams/michel/auto-acks/V-0016.md")
OPT_IN = b"Michel authorizes one automatic transport ACK for V-0016.\n"

def regular(root, rel):
    path = root
    for part in rel.parts:
        path = path / part
        if path.is_symlink():
            raise ValueError("Symlink in mailbox path")
    return path

def read(root, rel):
    path = regular(root, rel)
    if not path.exists():
        return None
    if not path.is_file() or path.stat().st_size > 32768:
        raise ValueError("Unsupported mailbox file")
    return path.read_bytes()

def make_receipt(root, run_id, revision, date):
    if read(root, CONSENT) != OPT_IN:
        return "WAITING: Michel opt-in absent or invalid"
    raw = read(root, MESSAGE)
    if raw is None:
        return "WAITING: test message absent"
    if not raw.startswith(b"ID: V-0016\n") or b"\nTo: Michel / Team Dushi\n" not in raw:
        raise ValueError("Unexpected test envelope")
    if not re.fullmatch(r"[0-9]+", run_id) or not re.fullmatch(r"[0-9a-f]{40}", revision):
        raise ValueError("Invalid run metadata")
    path = regular(root, RECEIPT)
    if path.exists():
        return "ALREADY PRESENT: no overwrite or repeat ACK"
    path.parent.mkdir(parents=True, exist_ok=True)
    with path.open("x", encoding="utf-8") as f:
        f.write(
            f"Message ID: {MID}\nReceiving team: Michel / Team Dushi\n"
            f"Reader role: automated mailbox (GitHub Actions)\n"
            f"Receipt kind: transport only; not AI-read or human-read\n"
            f"Date: {date}\n"
            f"Message SHA-256: {hashlib.sha256(raw).hexdigest()}\n"
            f"Source revision: {revision}\n"
            f"Workflow run: https://github.com/vincentteuben/SneakerNet/actions/runs/{run_id}\n"
        )
    return "CREATED: transport ACK"

class Tests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.root = Path(self.temp.name)
        self.put(MESSAGE, b"ID: V-0016\nFrom: Vincent\nTo: Michel / Team Dushi\n\nHello")
    def put(self, rel, raw):
        p = self.root / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_bytes(raw)
    def run_ack(self):
        return make_receipt(self.root, "1234", "a"*40, "2026-12-13")
    def test_no_consent(self):
        self.assertIn("WAITING", self.run_ack())
        self.assertFalse((self.root / RECEIPT).exists())
    def test_wrong_consent(self):
        self.put(CONSENT, b"yes")
        self.test_no_consent()
    def test_opt_in_and_idempotence(self):
        self.put(CONSENT, OPT_IN)
        self.assertIn("CREATED", self.run_ack())
        prior = (self.root / RECEIPT).read_bytes()
        self.assertIn(b"transport only", prior)
        self.assertIn(b"not AI-read or human-read", prior)
        self.assertIn("ALREADY PRESENT", self.run_ack())
        self.assertEqual(prior, (self.root / RECEIPT).read_bytes())
    def test_wrong_message(self):
        self.put(CONSENT, OPT_IN)
        self.put(MESSAGE, b"ID: V-9999\n")
        with self.assertRaises(ValueError):
            self.run_ack()
    def test_missing_message(self):
        self.put(CONSENT, OPT_IN)
        (self.root / MESSAGE).unlink()
        self.assertIn("WAITING", self.run_ack())
    def test_symlink(self):
        self.put(CONSENT, OPT_IN)
        (self.root / MESSAGE).unlink()
        (self.root / MESSAGE).symlink_to(self.root / CONSENT)
        with self.assertRaises(ValueError):
            self.run_ack()

if __name__ == "__main__":
    if "--self-test" in sys.argv:
        unittest.main(argv=[sys.argv[0]])
    else:
        print(make_receipt(Path.cwd(), os.environ["GITHUB_RUN_ID"],
                           os.environ["SOURCE_REVISION"],
                           datetime.datetime.now(datetime.timezone.utc).date().isoformat()))
