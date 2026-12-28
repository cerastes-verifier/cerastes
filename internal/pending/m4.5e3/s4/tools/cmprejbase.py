#!/usr/bin/env python3
"""cmprejbase.py <new rej-out>: the raw rejection outputs of S/base/rej-out (S15's run of the merged tree, one file rerun by us) against a new run over W,
with the checkout and binary paths of both normalized."""
import os, sys, re
W = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m4.5e3'
S = W + '/build/m4.5e3/s4'
A = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15'
def norm(t):
    t = t.replace(A + '/build/s15/s3/join-wt', '@WT@').replace(A + '/build/s15/s3/frozen/join', '@BIN@').replace(S + '/frozen/base1', '@BIN@')
    t = t.replace(S + '/edg-backend/rr', '@WT@').replace(A, '@WT@')
    t = re.sub(re.escape(S) + r'/frozen/[A-Za-z0-9_.-]+', '@BIN@', t)
    t = re.sub(re.escape(S) + r'/[A-Za-z0-9_.-]+-wt', '@WT@', t)
    return t.replace(W, '@WT@').replace('@WT@/build/', '@BIN@/')
new = sys.argv[1]
a, b = set(os.listdir(S + '/base/rej-out')), set(os.listdir(new))
diff = [f for f in sorted(a & b) if norm(open(f'{S}/base/rej-out/{f}').read()) != norm(open(f'{new}/{f}').read())]
print(f'{len(a & b)} compared, {len(diff)} differ, only base: {len(a - b)}, only new: {len(b - a)}')
for f in diff[:30]:
    print('differs', f)
for f in sorted(a - b)[:20]:
    print('only base', f)
for f in sorted(b - a)[:20]:
    print('only new', f)
