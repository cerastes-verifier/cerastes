"""cmpvpr.py <a> <b>: the kept Viper of two regenerations, byte for byte (.vpr); .map files with the drivers' own trees normalized."""
import re, sys
from pathlib import Path
a, b = map(Path, sys.argv[1:3])
R = rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/cxx-library/(?:build/cxx-library/s4/[A-Za-z0-9_.-]+-wt/)?'
fa, fb = ({str(p.relative_to(d)) for p in d.rglob('*') if p.is_file()} for d in (a, b))
def norm(p):
    return re.sub(R, b'W/', p.read_bytes())
raw = [n for n in sorted(fa & fb) if n.endswith('.vpr') and (a / n).read_bytes() != (b / n).read_bytes()]
d = [n for n in sorted(fa & fb) if norm(a / n) != norm(b / n)]
print(f"both {len(fa & fb)} ({sum(n.endswith('.vpr') for n in fa & fb)} .vpr), only first {len(fa - fb)}, only second {len(fb - fa)}; .vpr that differ in a byte {len(raw)}, files that differ but for the trees' paths {len(d)}")
for n in sorted(fa ^ fb)[:60]: print("  one side only", "first" if n in fa else "second", n)
for n in d[:40]: print("  differs", n)
