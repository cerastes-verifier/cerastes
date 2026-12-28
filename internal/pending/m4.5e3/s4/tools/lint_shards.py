#!/usr/bin/env python3
"""shards.py <scripts dir> <module> <N> <out dir>: run every test class of the module in N shards at once; every test
the loader finds is in exactly one shard; the sum of the Ran counts is compared with the loader's total."""
import collections
import importlib
import re
import subprocess
import sys
import unittest
from pathlib import Path

scripts, module, n, out = Path(sys.argv[1]), sys.argv[2], int(sys.argv[3]), Path(sys.argv[4])
sys.path.insert(0, str(scripts))
mod = importlib.import_module(module)
assert Path(mod.__file__).parent == scripts


def walk(s):
    for t in s:
        if isinstance(t, unittest.TestSuite):
            yield from walk(t)
        else:
            yield t


size = collections.Counter(type(t).__name__ for t in walk(unittest.defaultTestLoader.loadTestsFromModule(mod)))
total = sum(size.values())
shards, load = [[] for _ in range(n)], [0] * n
for c, k in sorted(size.items(), key=lambda kv: (-kv[1], kv[0])):
    i = load.index(min(load))
    shards[i].append(c)
    load[i] += k
out.mkdir(parents=True, exist_ok=True)
procs = []
for i, s in enumerate(shards):
    log = open(out / f"shard{i}.log", "w")
    procs.append(subprocess.Popen(["nice", sys.executable, str(scripts / f"{module}.py"), *s], stdout=log, stderr=subprocess.STDOUT))
rcs = [p.wait() for p in procs]
ran = 0
for i in range(n):
    text = (out / f"shard{i}.log").read_text()
    m = re.search(r"(?m)^Ran (\d+) tests? in ([\d.]+)s", text)
    ran += int(m.group(1)) if m else 0
    tail = [ln for ln in text.splitlines() if ln.startswith(("OK", "FAILED", "Ran "))]
    print(f"shard{i} rc={rcs[i]} {' | '.join(tail[-2:])}")
print(f"{module}: loader total {total}, ran {ran}, {len(size)} classes, exit codes {rcs}")
sys.exit(0 if ran == total and not any(rcs) else 1)
