#!/usr/bin/env python3
# audit C-c: one line per d-probe: name, mark, the probe text, the outcome in each mode (V verified, E<cats@line> errors, R<line:tag> rejected, X exit 3)
import re, os, glob, sys
A = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
pat = sys.argv[1] if len(sys.argv) > 1 else 'd/d_*.c'
for src in sorted(glob.glob(os.path.join(A, pat))):
    b = os.path.basename(src)
    lines = open(src).read().split('\n')
    probe = lines[13]
    mark = re.search(r'/\*([RW?])\*/', probe)
    mark = mark.group(1) if mark else ' '
    m = re.search(r'(cerastes_forall\(.*?\)\)?|first\(.*?\) == \d|pick\(.*?\) == \d)', probe)
    text = m.group(1) if m else probe[:90]
    outs = []
    for mode in ('c23', 'c++20'):
        o = os.path.join(A, 'out', f'{b}.{mode}.txt')
        if not os.path.exists(o):
            outs.append('-'); continue
        t = open(o).read()
        rc = (re.findall(r'^rc=(\d+)', t, re.M) or ['?'])[-1]
        if rc == '0': outs.append('V')
        elif rc == '1':
            e = sorted({f"{m.group(2)}@{m.group(1)}" for m in re.finditer(r'^[^\n:"]*:(\d+): error: ([a-z-]+):', t, re.M)})
            outs.append('E[' + ','.join(e) + ']')
        elif rc == '2':
            e = sorted({f"{m.group(1)}:{m.group(2).replace('cerastes-','')}" for m in re.finditer(r'^"[^"]*", line (\d+): error #([A-Za-z0-9_-]+)', t, re.M)})
            outs.append('R[' + ','.join(e) + ']')
        else: outs.append('X(rc=' + rc + ')')
    print(f'{b[:-2]:8} {mark} {text[:62]:62} | {outs[0]:38} | {outs[1]}')
