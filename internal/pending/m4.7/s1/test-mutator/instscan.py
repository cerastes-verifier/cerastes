#!/usr/bin/env python3
# Predicate instances and getter applications over a LOADED place (a `*`, `->`, `.`,
# `[`) inside an annotation (not inside a predicate's body).  Also `&x` arguments.
import os, re
exec(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'textscan.py')).read().split("FNPTR = ")[0])
ANNOT = re.compile(r'CERASTES_(?:REQUIRES|PRE|ENSURES|POST|INVARIANT|DECREASES|CHECK|FOLD|UNFOLD|GHOST|LEMMA)\s*\(|\[\[\s*cerastes::(?:requires|ensures|invariant|decreases|check|fold|unfold|ghost)\s*\(')
PRED = re.compile(r'(?:CERASTES_PREDICATE|CERASTES_PURE|\[\[\s*cerastes::(?:predicate|pure)\s*\]\])[\w\s\*:<>]*?\b([A-Za-z_]\w*)\s*\(')

def line(s, pos):
    return s.count("\n", 0, pos) + 1

def args(s, start):
    d, i = 1, start
    while i < len(s) and d:
        d += {'(': 1, ')': -1}.get(s[i], 0)
        i += 1
    return s[start:i-1]

def split(a):
    out, d, cur = [], 0, ''
    for c in a:
        if c in '([{': d += 1
        if c in ')]}': d -= 1
        if c == ',' and d == 0:
            out.append(cur); cur = ''
        else:
            cur += c
    return out + [cur]

def loaded(x):
    x = x.strip()
    x = re.sub(r'\([^()]*\*\s*\)', '', x)      # casts
    return bool(re.match(r'^\(*\*', x) or '->' in x or re.search(r'[\w\]\)]\.[A-Za-z_]', x) or '[' in x)

for d in DIRS:
    for base, _, names in os.walk(d):
        for n in sorted(names):
            if not n.endswith(('.c', '.cpp', '.h')):
                continue
            p = os.path.join(base, n)
            s = strip(open(p, errors='replace').read())
            preds = set(PRED.findall(s))
            if not preds:
                continue
            call = re.compile(r'(?<![\w.>])(' + '|'.join(sorted(map(re.escape, preds), key=len, reverse=True)) + r')\s*\(')
            for m in ANNOT.finditer(s):
                kind = re.search(r'(?i)(requires|pre|ensures|post|invariant|decreases|check|fold|unfold|ghost|lemma)', m.group(0)).group(1).lower()
                a = args(s, m.end())
                for c in call.finditer(a):
                    for arg in split(args(a, c.end())):
                        if loaded(arg):
                            print(f"{p}\t{line(s, m.start() )}\t{kind}\t{c.group(1)}({' '.join(arg.split())})")
