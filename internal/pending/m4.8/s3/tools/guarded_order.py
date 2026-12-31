#!/usr/bin/env python3
"""guarded_order.py: the residue shape unorder.py refuses (a GUARDED complete-object row, `assert G ==> (test)`), checked
here without widening the tool: every such row must be followed, in its method, by C's order of the SAME two operands,
one value to a row; then unorder's own line inverse must give the reference's text and map, one `rank` line less."""
import re, sys
from pathlib import Path
S = Path(__file__).resolve().parent
sys.argv, args = sys.argv[:1], sys.argv[1:]
src = (S / 'classify.py').read_text()
ns = {}
exec(src[:src.index('def main():')].replace('KIND = sys.argv[1]', "KIND = 'vpr'"), ns)
unorder = dict(ns['TOOLS'])['m48']
def guarded_rows(line):
    """(a, b) of a row `assert GUARD ==> (test)`."""
    t = line.strip()
    if not t.startswith('assert ') or ' ==> (' not in t:
        return []
    out = []
    for a, b in sorted(unorder.complete_tests(t)):
        if t.endswith(f' ==> ({unorder.complete_test(a, b)})'):
            out.append((a, b))
    return out
for f in args:
    j, jm = ns['pair'](ns['JD'], f)
    t, tm = ns['pair'](ns['SIDES']['s19'], f)
    lines = j.split('\n')
    rows, problems, nrows, nvals = {}, [], 0, 0
    for i, line in enumerate(lines, 1):
        if unorder.MEMBER.match(line):
            problems += [f'row without value: {k}' for k, n in rows.items() if n]; rows = {}
        g = guarded_rows(line)
        for k in g:
            rows[k] = rows.get(k, 0) + 1; nrows += 1
        for a, b, op in sorted(unorder.orderings(line)):
            n = line.count(unorder.c_order(a, b, op))
            if n > rows.get((a, b), 0):
                problems.append(f'L{i}: value without row ({op})')
            else:
                rows[(a, b)] -= n; nvals += n
    problems += [f'row without value: {k[0][:40]}' for k, n in rows.items() if n]
    # the line inverse of the tool itself, without its pair check; then the other rows' tools
    saved = unorder.pair_check
    unorder.pair_check = lambda _l: None
    jt, jtm, ref = ns['chain'](j, jm, {'s19'}, t)
    unorder.pair_check = saved
    same = (jt == t, jtm == tm)
    print(f'{f}\trows {nrows} values {nvals} problems {problems[:3]}\ttext={same[0]} map={same[1]}\t{ref}')
