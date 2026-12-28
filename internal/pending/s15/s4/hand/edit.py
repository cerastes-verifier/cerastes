# edit.py <in.vpr> <out.vpr> <old> <new> [<old> <new> ...]: each old must occur exactly once (or N times with old given as N@old)
import sys
t = open(sys.argv[1]).read()
a = sys.argv[3:]
for i in range(0, len(a), 2):
    old, new = a[i], a[i+1]
    n = 1
    if '@' in old[:3]:
        n, old = old.split('@', 1); n = int(n)
    if t.count(old) != n:
        sys.exit("count %d != %d for %r" % (t.count(old), n, old))
    t = t.replace(old, new)
open(sys.argv[2], 'w').write(t)
