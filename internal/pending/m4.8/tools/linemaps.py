#!/usr/bin/env python3
"""Check each port's "Line map (this file : VeriFast's)" against its original.
Prints per port: entry count, exact matches, and the entries whose two lines differ (read by eye)."""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
from vf_differential import ORIGINALS
PORTS = os.path.join(HERE, "..", "..", "..", "..", "tests", "memory", "verifast")

def original_of(port):
    stem = port[:-2]
    if stem in ORIGINALS: return stem
    return {"globals_heap": "globals", "globals_struct": "globals", "swap_main": "swap"}[stem]

def norm(s):
    return " ".join(s.split())

def read_map(lines):
    for n, line in enumerate(lines, 1):
        if line.startswith("//") and "Line map (this file" in line:
            text = line.split("VeriFast's):", 1)[1]
            k = n
            while not re.search(r"\d+ : \d+", text) or (k < len(lines) and re.match(r"//\s+\d+ : \d+", lines[k])):
                text += " " + lines[k][2:]
                k += 1
            text = text.split("(lines of this file")[0].split("(no counterpart")[0]
            return n, [(int(a), int(b)) for a, b in re.findall(r"(\d+) : (\d+)", text)]
    return None, []

def main():
    only = sys.argv[1:]
    for port in sorted(os.listdir(PORTS)):
        if not port.endswith(".c") or (only and port[:-2] not in only): continue
        lines = open(os.path.join(PORTS, port)).read().split("\n")
        orig = open(os.path.join(HERE, "orig", ORIGINALS[original_of(port)][0])).read().split("\n")
        at, pairs = read_map(lines)
        exact, differ = 0, []
        for p, o in pairs:
            a = norm(lines[p - 1]) if p <= len(lines) else "<no line>"
            b = norm(orig[o - 1]) if o <= len(orig) else "<no line>"
            if a == b and a: exact += 1
            else: differ.append((p, o, a, b))
        print("=== %s (map at line %s): %d entries, %d exact, %d differ" % (port, at, len(pairs), exact, len(differ)))
        for p, o, a, b in differ:
            print("  %d:%d  %s  ||  %s" % (p, o, a[:60], b[:60]))

if __name__ == "__main__":
    main()
