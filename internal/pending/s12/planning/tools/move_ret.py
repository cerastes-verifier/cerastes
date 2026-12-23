#!/usr/bin/env python3
"""Spike tool (S12 planning): move the rows of every `return` that stands inside a Viper `while`
to a landing block before `label l_end`.  usage: move_ret.py in.vpr out.vpr  (reads in.vpr.map if present)
The moved block starts after the last `res... :=` assignment of the return (non-void), else at the first row
of the contiguous tail that maps to the return's C line (void)."""
import sys, re
src, dst = sys.argv[1], sys.argv[2]
L = open(src).read().split('\n')
cmap = {}
try:
    for ln in open(src + '.map'):
        p = ln.rstrip('\n').split('\t')
        if len(p) >= 6 and p[0].isdigit():
            cmap.setdefault(int(p[0]), (p[4], p[5]))
except FileNotFoundError:
    pass
ind = lambda s: len(s) - len(s.lstrip(' '))
out = []; org = []; i = 0; n = len(L); k = 0; report = []
while i < n:
    if not L[i].startswith('method '):
        out.append(L[i]); org.append(i + 1); i += 1; continue
    # method: find its end (a line that is exactly '}' at column 0) 
    j = i
    while j < n and L[j] != '}' : j += 1
    M = L[i:j+1]
    if '{' not in M:          # abstract method (no body)
        j = i
        while j < n and L[j].strip() != '' : j += 1
        out.extend(L[i:j]); org.extend(range(i + 1, j + 1)); i = j; continue
    base = i
    stack = []; pending = None; moves = []   # (start, goto index) in M
    for a, ln in enumerate(M):
        s = ln.strip()
        if s.startswith('while '): pending = 'while'; continue
        if s.startswith('method '): pending = 'method'
        if s == '{': stack.append(pending or 'blk'); pending = None; continue
        if s.startswith('} else'):
            stack and stack.pop(); stack.append('if'); continue
        if s == '}': stack and stack.pop(); continue
        if s.endswith('{'): stack.append('if'); continue
        if s == 'goto l_end' and stack.count('while') > 0:
            g = ind(ln); b = a - 1; start = None
            # walk back inside the same block
            cl = None
            for c in range(a - 1, -1, -1):
                if (base + c + 1) in cmap: cl = cmap[base + c + 1][0]; break
            first_same = a
            while b >= 0 and ind(M[b]) >= g and M[b].strip() != '{':
                t = M[b].strip()
                if ind(M[b]) == g and re.match(r'res\w* := ', t): start = b + 1; break
                if ind(M[b]) == g and (base + b + 1) in cmap and cmap[base + b + 1][0] != cl: break
                first_same = b; b -= 1
            if start is None: start = first_same
            moves.append((start, a, g))
    if not moves:
        out.extend(M); org.extend(range(base + 1, base + len(M) + 1)); i = j + 1; continue
    drop = set(); repl = {}; landings = []
    for (start, a, g) in moves:
        k += 1
        rows = [('  ' + r[g:]) if r.strip() else r for r in M[start:a]]
        landings.append((['  label l_ret__%d' % k] + rows + ['  goto l_end'], [0] + list(range(base + start + 1, base + a + 1)) + [0]))
        for x in range(start, a): drop.add(x)
        repl[a] = ' ' * g + 'goto l_ret__%d' % k
        report.append((base + start + 1, base + a + 1, len(rows)))
    for a, ln in enumerate(M):
        if a in drop: continue
        if ln == '  label l_end':
            out.append('  goto l_end'); org.append(0)
            for lb, lo in landings: out.extend(lb); org.extend(lo)
        out.append(repl.get(a, ln)); org.append(base + a + 1)
    i = j + 1
open(dst, 'w').write('\n'.join(out))
open(dst + '.origin', 'w').write('\n'.join(str(x) for x in org))
for r in report: print('moved rows of the return at vpr lines %d..%d (%d rows)' % r)
if not report: print('no return inside a loop')
