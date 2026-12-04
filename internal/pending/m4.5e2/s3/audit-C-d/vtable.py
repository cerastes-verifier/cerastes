#!/usr/bin/env python3
# audit C-d: one line per V1 probe: name, sign, form, offset, then the outcome in each mode
import re, sys, os
A = os.path.dirname(os.path.abspath(__file__))
def outcome(path):
    if not os.path.exists(path):
        return '-'
    t = open(path, errors='replace').read()
    rc = re.findall(r'rc=(\d+)\s*$', t)
    rc = rc[-1] if rc else '?'
    if rc == '0':
        return 'VERIFIED(vacuous)'
    if rc == '3':
        return 'EXIT3'
    if rc == '2':
        errs = re.findall(r'line (\d+): error (#[\w-]+): (.*)', t)
        out = []
        for ln, tag, msg in errs:
            if 'is a negative constant' in msg: k = 'NEG'
            elif 'built of constants but its value' in msg: k = 'UNK'
            elif tag.startswith('#cerastes'): k = tag[10:] + ':' + msg[:70]
            else: k = 'FE' + tag + ':' + msg[:50]
            s = 'R@%s:%s' % (ln, k)
            if s not in out: out.append(s)
        return ' | '.join(out) if out else 'rc=2 (no error parsed)'
    if rc == '1':
        errs = re.findall(r':(\d+): error: ([\w-]+):', t)
        return 'E ' + ','.join(sorted(set('%s@%s' % (c, l) for l, c in errs)))
    return 'rc=' + rc
rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(A, 'v', 'table.in'))]
for fn, modes, sign, form, off in rows:
    r = []
    for m in (['c23', 'c++20'] if fn.endswith('.c') else ['c++20']):
        r.append('%s: %s' % (m, outcome(os.path.join(A, 'out', '%s.%s.txt' % (fn, m)))))
    print('%-34s %-6s %-6s `%s`\n      %s' % (fn, sign, form, off, '\n      '.join(r)))
