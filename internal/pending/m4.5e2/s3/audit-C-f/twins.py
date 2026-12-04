#!/usr/bin/env python3
# audit C-f: the full runs (ok + wrong twin in one file) on e2-j45: exit status and every verification error's line and category; the expected line is in the file's /*W Ln*/ comment
import os, re, sys
out = []
for d in ('e', 'e2', 'e3'):
    for f in sorted(os.listdir(d)):
        src = open(os.path.join(d, f)).read()
        exp = sorted(set(int(x) for x in re.findall(r'/\*W L(\d+)', src)))
        for m in ('c23', 'c++20'):
            p = 'out/%s.%s.txt' % (f, m)
            if not os.path.exists(p):
                continue
            t = open(p, errors='replace').read()
            rc = re.search(r'rc=(\d+)\s*$', t)
            rc = rc.group(1) if rc else '?'
            errs = sorted((int(a), b) for a, b in re.findall(r':(\d+): error: ([a-z-]+):', t))
            if rc == '2':
                continue
            other = 'TIMEOUT' if 'did not finish' in t else ('INTERNAL' if 'internal' in t.lower() else '')
            lines = sorted(set(e[0] for e in errs))
            verdict = 'as expected' if lines == exp and rc == '1' else ('CHECK' if rc != '2' else '')
            out.append('%s | %s | rc %s | expected error line(s) %s | errors %s %s| %s' % (f, m, rc, exp, ['L%d %s' % e for e in errs], other + ' ' if other else '', verdict))
print('\n'.join(out))
