#!/usr/bin/env python3
"""counts.py KIND CLASS.tsv: without any inverse tool, per residue program the counts of proof rows (assert, invariant,
requires, ensures, assume, inhale, exhale lines; `&&` and `==>` within them).  Two owners: J-B = (T1-B)+(T2-B).  One
owner X changed by others: no count of J below X's."""
import re, sys
from pathlib import Path
from collections import Counter
S = Path(__file__).resolve().parent
KIND, tsv = sys.argv[1], sys.argv[2]
sys.argv = sys.argv[:1]
ns = {}
src = (S / 'classify.py').read_text()
exec(src[:src.index('def main():')].replace('KIND = sys.argv[1]', f"KIND = '{KIND}'"), ns)
KEYS = ('assert', 'invariant', 'requires', 'ensures', 'assume', 'inhale', 'exhale', 'fold', 'unfold')
def count(t):
    c = Counter()
    for line in (t or '').split('\n'):
        w = line.strip().split(' ', 1)[0]
        if w in KEYS:
            c[w] += 1
            c[w + ' &&'] += line.count(' && ')
            c[w + ' ==>'] += line.count(' ==> ')
    return c
n = bad = 0
for l in Path(tsv).read_text().splitlines():
    why, f, own, v, *_ = l.split('\t')
    if v == 'ABSENT-IN-JOIN':
        continue
    owners = [o for o in own.split(',') if o and o != 'cxx']
    j = count(ns['pair'](ns['JD'], f)[0]); b = count(ns['pair'](ns['BD'], f)[0])
    ts = {o: count(ns['pair'](ns['SIDES'][o], f)[0]) for o in owners}
    keys = set(j) | set(b) | set().union(*ts.values())
    n += 1
    if len(owners) >= 2:
        d = {k: (j[k] - b[k]) - sum(t[k] - b[k] for t in ts.values()) for k in keys}
        d = {k: x for k, x in d.items() if x}
        if d:
            bad += 1; print(f'ADD {f} {owners} {d}')
    else:
        d = {k: j[k] - ts[owners[0]][k] for k in keys if j[k] < ts[owners[0]][k]}
        if d:
            bad += 1; print(f'LESS {f} {owners} {d}')
print(f'{n} programs, {bad} with a difference', file=sys.stderr)
