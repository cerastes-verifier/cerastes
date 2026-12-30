#!/usr/bin/env python3
"""The entries of the line maps that need an eye: low similarity, or a neighbouring line of the original fits better."""
import os, re, sys, difflib
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from linemaps import *

def canon(s):
    s = s.replace("//@", "").replace("CERASTES_", "").replace("cerastes_", "")
    for a, b in (("NULL", "0"), ("(void)", "()"), ("check(", "assert("), ("CHECK(", "assert("), ("UNFOLD", "open"), ("FOLD", "close"), ("REQUIRES", "requires"), ("ENSURES", "ensures"), ("INVARIANT", "invariant")):
        s = s.replace(a, b)
    return "".join(s.split()).rstrip(";")

def sim(a, b):
    return difflib.SequenceMatcher(None, canon(a), canon(b)).ratio()

def run(names):
    for port in sorted(os.listdir(PORTS)):
        if not port.endswith(".c") or port[:-2] not in names: continue
        lines = open(os.path.join(PORTS, port)).read().split("\n")
        orig = open(os.path.join(HERE, "orig", ORIGINALS[original_of(port)][0])).read().split("\n")
        at, pairs = read_map(lines)
        print("===", port)
        for p, o in pairs:
            a, b = lines[p - 1].strip(), orig[o - 1].strip() if o <= len(orig) else "<none>"
            s = sim(a, b)
            better = [(sim(a, orig[q - 1]), q) for q in (o - 2, o - 1, o + 1, o + 2) if 0 < q <= len(orig) and canon(orig[q - 1])]
            top = max(better, default=(0, 0))
            if canon(a) in ("{", "}", "") and canon(a) == canon(b): continue
            if s < 0.55 or top[0] > s + 0.2:
                print("  %d:%d %.2f%s  %s || %s" % (p, o, s, (" (%d fits %.2f)" % (top[1], top[0])) if top[0] > s + 0.2 else "", a[:55], b[:55]))

run(sys.argv[1:])
