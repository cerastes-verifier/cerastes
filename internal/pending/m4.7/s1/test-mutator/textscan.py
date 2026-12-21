#!/usr/bin/env python3
# Text cross-check of astscan.py, run from the worktree root: what clang does not
# see (annotation arguments, preprocessed-out blocks, files that failed to parse).
import os, re, sys
DIRS = ["tests", "doc/modules/ROOT/examples"]

def strip(s):
    s = re.sub(r'/\*.*?\*/', lambda m: re.sub(r'[^\n]', ' ', m.group(0)), s, flags=re.S)
    s = re.sub(r'//[^\n]*', '', s)
    return re.sub(r'"(\\.|[^"\\\n])*"', '""', s)

FNPTR = re.compile(r'\(\s*(\*+|\*\s*const\s+|\^)\s*(const\s+)?[A-Za-z_]*\s*(\[[^\]]*\]\s*)*\)\s*\(')
FNTD = re.compile(r'\btypedef\b[^;{}()]*?\b[A-Za-z_]\w*\s*\([^;{}]*\)[^;{}]*;|\busing\s+\w+\s*=\s*[\w\s\*&]*\([^;{}]*\)\s*;')
ANNOT = re.compile(r'CERASTES_(?:REQUIRES|PRE|ENSURES|POST|INVARIANT|DECREASES|CHECK|FOLD|UNFOLD|GHOST|LEMMA)\s*\(|\[\[\s*cerastes::(?:requires|ensures|invariant|decreases|check|fold|unfold|ghost)\s*\(')
FNDEF = re.compile(r'^[A-Za-z_][\w \t\*:<>&,]*?\b([A-Za-z_]\w*)\s*\(', re.M)

def args(s, start):
    d, i = 1, start
    while i < len(s) and d:
        d += {'(': 1, ')': -1}.get(s[i], 0)
        i += 1
    return s[start:i-1]

def line(s, pos):
    return s.count('\n', 0, pos) + 1

for d in DIRS:
    for base, _, names in os.walk(d):
        for n in sorted(names):
            if not n.endswith(('.c', '.cpp', '.h')):
                continue
            p = os.path.join(base, n)
            s = strip(open(p, errors='replace').read())
            for m in FNPTR.finditer(s):
                if 'cerastes_seq_tag_' in s[m.start():m.start()+80]:
                    continue
                print(f"{p}\t{line(s, m.start())}\ttext-fnptr\t{s[m.start():m.start()+50]!r}")
            for m in FNTD.finditer(s):
                if 'cerastes_seq' not in m.group(0) and '(*' not in m.group(0):
                    print(f"{p}\t{line(s, m.start())}\ttext-fntype\t{m.group(0)[:80]!r}")
            funcs = set(FNDEF.findall(s)) - {'if', 'while', 'for', 'switch', 'return', 'sizeof'}
            for m in ANNOT.finditer(s):
                a = args(s, m.end())
                # the first argument of forall / cerastes_forall is the quantified function
                a2 = re.sub(r'(cerastes_forall|cerastes::forall)\s*\(\s*&?\s*[A-Za-z_][\w:]*', 'forall(', a)
                for im in re.finditer(r'(?<![\w.>])(&\s*)?([A-Za-z_]\w*)(?!\w)(?!\s*[\(<])', a2):
                    if im.group(2) in funcs and not re.search(r'(->|\.)\s*$', a2[:im.start()]):
                        print(f"{p}\t{line(s, m.start())}\ttext-annot-desig\t{im.group(0)} in {a[:70]!r}")
