#!/usr/bin/env python3
"""Align each port with its original (difflib over normalized lines); report map entries that an aligned
block of two or more lines contradicts."""
import os, re, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from linemaps import *
from linemaps_sim import canon

total = 0
for port in sorted(os.listdir(PORTS)):
    if not port.endswith(".c"): continue
    lines = open(os.path.join(PORTS, port)).read().split("\n")
    orig = open(os.path.join(HERE, "orig", ORIGINALS[original_of(port)][0])).read().split("\n")
    a = [(i, canon(l)) for i, l in enumerate(lines, 1) if l.strip() and not l.startswith("// ")]
    b = [(i, canon(l)) for i, l in enumerate(orig, 1) if canon(l) and not l.strip().startswith("//@")]
    aligned = {}
    m = difflib.SequenceMatcher(None, [x[1] for x in a], [x[1] for x in b], autojunk=False)
    for blk in m.get_matching_blocks():
        if blk.size >= 2:
            for k in range(blk.size):
                aligned[a[blk.a + k][0]] = b[blk.b + k][0]
    at, pairs = read_map(lines)
    bad = [(p, o, aligned[p]) for p, o in pairs if p in aligned and aligned[p] != o and canon(lines[p-1]) not in ("{", "}")]
    order = [(p, o) for (p, o), (p0, o0) in zip(pairs[1:], pairs) if p <= p0]
    total += len(bad)
    if bad or order:
        print(port, "contradicted (port, map, aligned):", bad, "out of order in port lines:", order)
print("contradictions:", total)

# one line at a time: the map's line differs, and exactly one line within 4 of it has the port line's text
def bare(s):
    return canon(s).replace("(", "").replace(")", "")

print("--- single lines")
for port in sorted(os.listdir(PORTS)):
    if not port.endswith(".c"): continue
    lines = open(os.path.join(PORTS, port)).read().split("\n")
    orig = open(os.path.join(HERE, "orig", ORIGINALS[original_of(port)][0])).read().split("\n")
    for p, o in read_map(lines)[1]:
        x = bare(lines[p - 1])
        if x in ("", "{", "}") or bare(orig[o - 1]) == x: continue
        near = [q for q in range(max(1, o - 4), min(len(orig), o + 4) + 1) if bare(orig[q - 1]) == x]
        if near: print("  %s %d:%d should be %s  %s" % (port, p, o, near, lines[p - 1].strip()[:50]))
