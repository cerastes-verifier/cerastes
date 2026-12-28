"""cmpvpr.py <base/vpr> <new/vpr> <base checkout> <new checkout> [more checkouts]: Viper and maps of two regenerations, byte for byte and with the checkout paths
(longest first: a frozen worktree lies inside W) normalized."""
import os, sys
base, new, bwt, nwt, *more = sys.argv[1:]
roots = sorted([bwt, nwt, *more], key=len, reverse=True)
def walk(r):
    d = {}
    for x, _, fs in os.walk(r):
        for f in fs:
            if f in ('MANIFEST', '.regen.lock'):
                continue
            p = os.path.join(x, f)
            d[os.path.relpath(p, r)] = p
    return d
A, B = walk(base), walk(new)
def norm(p):
    with open(p, 'rb') as h:
        d = h.read()
    for r in roots:
        d = d.replace(r.encode(), b'@WT@')
    return d
def raw(p):
    with open(p, 'rb') as h:
        return h.read()
for kind, suf in (('viper', '.vpr'), ('map', '.map')):
    a = {k for k in A if k.endswith(suf)}
    b = {k for k in B if k.endswith(suf)}
    both = a & b
    differ = [k for k in sorted(both) if raw(A[k]) != raw(B[k])]
    real = [k for k in differ if norm(A[k]) != norm(B[k])]
    print('%s: %d base, %d new, %d compared, %d differ byte for byte, %d differ with the checkout paths normalized; only base %d, only new %d'
          % (kind, len(a), len(b), len(both), len(differ), len(real), len(a - b), len(b - a)))
    for k in real[:10]:
        print('  differs', k)
    for k in sorted(a - b)[:10]:
        print('  only base', k)
    for k in sorted(b - a)[:20]:
        print('  only new', k)
print('other files:', sorted(k for k in set(A) | set(B) if not k.endswith(('.vpr', '.map')))[:5])
