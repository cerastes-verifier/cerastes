"""cmptexts2.py <a> <b>: refusal texts of two rejtexts.py directories; the drivers' own paths (proof-*/bin, the checkout compiled in) are normalized."""
import re, sys
from pathlib import Path
a, b = map(Path, sys.argv[1:3])
R=r'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/cxx-library/'
def norm(p):
    s = p.read_text(errors='replace')
    s = re.sub(R+r'build/cxx-library/s1/proof-[A-Za-z0-9_-]+/bin/', 'BIN/', s)
    s = re.sub(R+r'(build/cxx-library/s1/(?:[A-Za-z0-9_.-]+-wt|base-tree)/)?', 'W/', s)
    s = re.sub(r'/tmp/[A-Za-z0-9_.-]+', '/tmp/X', s)
    return re.sub(r'\b\d+\.\d+ ?s\b', 'T', s)
na, nb = {p.name for p in a.iterdir()}, {p.name for p in b.iterdir()}
d = [n for n in sorted(na & nb) if norm(a / n) != norm(b / n)]
print(f"both {len(na & nb)}, only first {len(na - nb)}, only second {len(nb - na)}, texts differ {len(d)}")
for n in d[:40]: print("  differs", n)
