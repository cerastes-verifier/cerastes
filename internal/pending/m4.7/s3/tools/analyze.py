# usage: analyze.py : compares $S/base/rej-out with $S/x5/rej-out after mapping the base worktree and binaries to the snapshot's
import os, sys, difflib
S = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.7/build/m4.7/s3'
def norm(t):
    t = t.replace(S + '/base-wt', S + '/audit-x5-wt').replace(S + '/frozen/base', S + '/frozen/x5')
    return t
a = {n: norm(open(f'{S}/base/rej-out/{n}', errors='replace').read()) for n in os.listdir(f'{S}/base/rej-out')}
b = {n: norm(open(f'{S}/x5/rej-out/{n}', errors='replace').read()) for n in os.listdir(f'{S}/x5/rej-out')}
print('base', len(a), 'new', len(b))
gone = sorted(set(a) - set(b))
new = sorted(set(b) - set(a))
diff = sorted(n for n in set(a) & set(b) if a[n] != b[n])
print('gone', len(gone), *gone, sep='\n  ')
print('new', len(new), *new, sep='\n  ')
print('changed', len(diff))
for n in diff:
    print('=====', n)
    for l in difflib.unified_diff(a[n].splitlines(), b[n].splitlines(), lineterm='', n=0):
        if not l.startswith(('---', '+++', '@@')):
            print(l[:700])
