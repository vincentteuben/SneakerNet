#!/usr/bin/env python3
"""Deliberate faults, one at a time.

usage: python3 run_fast.py LIST.py /path/to/PocketOS [index ...]

LIST.py holds MUTS: (name, file, the text as it is, the text with the fault).
Each fault is put in, `CXX=clang++ sh build.sh fast` runs, and the file is put
back as it was.

  pass     the fault was not noticed
  FAIL     a test failed
  CRASH    the run stopped
  nobuild  the fault does not compile
"""
import os, re, runpy, subprocess, sys

muts = runpy.run_path(sys.argv[1])["MUTS"]
root = sys.argv[2]
only = [int(a) for a in sys.argv[3:]]

def fast():
    try:
        r = subprocess.run("CXX=clang++ sh build.sh fast", shell=True, cwd=root,
                           capture_output=True, text=True, errors="replace", timeout=600)
    except subprocess.TimeoutExpired:
        return "HANG", []
    out = r.stdout + r.stderr
    if r.returncode == 0:
        return "pass", []
    fails = sorted(set(re.findall(r"\[ *FAIL(?:ED)? *\] *(\S+)", out)))
    counts = re.search(r"Tests: (\d+), assertions: (\d+), failed: (\d+)", out)
    if "error:" in out and not counts and not fails:
        return "nobuild", [line for line in out.splitlines() if "error:" in line][:2]
    if counts:
        return "FAIL", fails[:4] + [counts.group(0)]
    return "CRASH", fails[:3] + [line[:150] for line in out.splitlines()[-2:]]

results = []
for k, (name, file, old, new) in enumerate(muts):
    if only and k not in only:
        continue
    path = os.path.join(root, file)
    good = open(path).read()
    if good.count(old) != 1:
        print(k, name, "=> SKIPPED: the text is there", good.count(old), "times", flush=True)
        continue
    try:
        open(path, "w").write(good.replace(old, new))
        verdict, detail = fast()
    finally:
        open(path, "w").write(good)
    print(k, name, "=>", verdict, detail, flush=True)
    results.append(verdict)
print("SUMMARY", {v: results.count(v) for v in sorted(set(results))})
