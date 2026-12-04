#!/usr/bin/env python3
# audit C-c: compare a probe's outputs with its marked lines.  A source line marked /*W*/ must draw at least one verification error,
# /*R*/ a rejection (exit 2) diagnostic; any error at an unmarked line is listed.  usage: cmp.py <source> [...]
import re, sys, os
A = os.path.dirname(os.path.abspath(__file__))
for src in sys.argv[1:]:
    b = os.path.basename(src)
    lines = open(src).read().split('\n')
    W = {i + 1 for i, l in enumerate(lines) if '/*W*/' in l}
    R = {i + 1 for i, l in enumerate(lines) if '/*R*/' in l}
    for mode in ('c23', 'c++20'):
        o = os.path.join(A, 'out', f'{b}.{mode}.txt')
        if not os.path.exists(o):
            continue
        txt = open(o).read()
        rc = re.findall(r'^rc=(\d+)', txt, re.M)
        rc = rc[-1] if rc else '?'
        errs = {}
        for m in re.finditer(r'^[^\n:"]*:(\d+): error: ([a-z-]+):', txt, re.M):
            errs.setdefault(int(m.group(1)), []).append(m.group(2))
        rej = {}
        for m in re.finditer(r'^"[^"]*", line (\d+): error #([A-Za-z0-9_-]+)', txt, re.M):
            rej.setdefault(int(m.group(1)), []).append(m.group(2))
        internal = 'internal' in txt
        msgs = []
        if rc == '3' or 'internal_inconsistency' in txt:
            msgs.append('EXIT3/INTERNAL')
        if rc == '124':
            msgs.append('TIMEOUT')
        missW = sorted(W - set(errs)); extraW = sorted(set(errs) - W)
        missR = sorted(R - set(rej)); extraR = sorted(set(rej) - R)
        if rc == '2':
            # a rejected file reports no verification verdict
            if missR: msgs.append(f'NOT-REJECTED {missR}')
            if extraR: msgs.append(f'unmarked rejection {[(l, rej[l]) for l in extraR]}')
            if W: msgs.append('file rejected: W lines undetermined')
        else:
            if R: msgs.append(f'NOT-REJECTED (rc {rc}) {sorted(R)}')
            if missW: msgs.append(f'VERIFIES-AGAINST-W {missW}')
            if extraW: msgs.append(f'unmarked error {[(l, errs[l]) for l in extraW]}')
        internal_rows = [l for l, c in errs.items() if 'internal' in c]
        if internal_rows: msgs.append(f'INTERNAL ROW {internal_rows}')
        print(f'{b} {mode} rc={rc} ' + ('OK' if not msgs else '; '.join(msgs)) + (f'  [W {sorted((l, errs[l][0]) for l in W & set(errs))}]' if W and rc != '2' else '') + (f'  [R {sorted(set(rej))}]' if rc == '2' else ''))
