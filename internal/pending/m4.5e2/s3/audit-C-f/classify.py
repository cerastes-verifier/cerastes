#!/usr/bin/env python3
# audit C-e: classify each rerun probe from its SOURCE: does it apply a `pure` function whose contract holds `cerastes_forall` to an argument that holds `+` or `&` (an offset pointer)?
# Class Q: expected exit 2 now; class N: expected the earlier outcome.  Prints the counts and every exception.
import os, re, sys
W = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3/build/m4.5e2'
E, D = W + '/audit-C-f', W + '/audit-C-d'
C = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.5e2-s3-local/build/audit-C-c'
def rc(path):
    try:
        t = open(path, errors='replace').read()
    except OSError:
        return None
    m = re.search(r'rc=(\d+)\s*$', t)
    return (m.group(1) if m else '?'), t
def split_args(s):
    out, depth, cur = [], 0, ''
    for ch in s:
        if ch in '([': depth += 1
        if ch in ')]': depth -= 1
        if ch == ',' and depth == 0:
            out.append(cur); cur = ''
        else:
            cur += ch
    out.append(cur)
    return out
def quantified_offset(src):
    text = re.sub(r'/\*.*?\*/', '', src, flags=re.S)
    text = '\n'.join(l for l in text.splitlines() if not l.lstrip().startswith('//'))
    callees = set()
    for m in re.finditer(r'CERASTES_PURE\s+[\w\s\*]+?\b(\w+)\s*\(([^)]*)\)([^{]*)\{', text):
        if 'cerastes_forall' in m.group(3):
            callees.add(m.group(1))
    hits = []
    for name in callees:
        for m in re.finditer(r'\b%s\s*\(' % re.escape(name), text):
            i, depth = m.end(), 1
            while i < len(text) and depth:
                depth += text[i] == '('; depth -= text[i] == ')'; i += 1
            inner = text[m.end():i - 1]
            before = text[max(0, m.start() - 40):m.start()]
            if re.search(r'CERASTES_PURE[\w\s\*]*$', before):
                continue  # the definition
            for a in split_args(inner):
                if re.search(r'[A-Za-z_\]\)]\s*\+|\+\s*[A-Za-z_(]|&\s*[A-Za-z_(]', a) and not re.fullmatch(r'\s*n\s*[+-]\s*\d+\s*', a):
                    hits.append('%s(%s)' % (name, inner.strip()))
                    break
    return callees, hits
rows, exc = [], []
for sub in ('x', 'b'):
    for f in sorted(os.listdir(E + '/' + sub)):
        src = open('%s/%s/%s' % (E, sub, f)).read()
        callees, hits = quantified_offset(src)
        for m in ('c23', 'c++20'):
            now = rc('%s/out/%s.%s.txt' % (E, f, m))
            if now is None:
                continue
            d = rc('%s/out/%s.%s.txt' % (D, f, m)); c = rc('%s/out/%s.%s.txt' % (C, f, m))
            before = d or c
            cls = 'Q' if hits else 'N'
            ok = None
            if cls == 'Q':
                ok = now[0] == '2'
            elif before is not None:
                ok = now[0] == before[0]
            rows.append((f, m, cls, before[0] if before else '-', now[0], ok))
            if ok is False:
                exc.append((f, m, cls, before[0] if before else '-', now[0], hits[:1]))
q = [r for r in rows if r[2] == 'Q']; n = [r for r in rows if r[2] == 'N']
print('runs', len(rows), '| class Q (quantified callee applied at an offset-looking argument):', len(q), 'runs, exit 2 now in', sum(1 for r in q if r[4] == '2'))
print('class N:', len(n), 'runs; same exit status as before in', sum(1 for r in n if r[5]), '; no earlier run for', sum(1 for r in n if r[5] is None))
from collections import Counter
print('Q runs by (before -> now):', sorted(Counter((r[3], r[4]) for r in q).items()))
print('N runs by (before -> now):', sorted(Counter((r[3], r[4]) for r in n).items()))
for e in exc:
    print('EXCEPTION', e)
if '-v' in sys.argv:
    for r in rows: print(r)
