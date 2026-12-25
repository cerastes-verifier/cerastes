"""cmptexts.py <a/rej-out> <b/rej-out>: refusal texts of the runs both have, worktree and temporary paths normalized."""
import re, sys
from pathlib import Path
a, b = Path(sys.argv[1]), Path(sys.argv[2])
def norm(p):
    s = p.read_text(errors='replace')
    s = re.sub(r'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/m4\.7/(?:build/m4\.7/s8/(?:[A-Za-z0-9_.-]+/)*?(?=(?:tests|src|scripts|include|doc|build|third_party)/))?', 'W/', s)  # any side tree
    s = re.sub(r'/tmp/[A-Za-z0-9_.-]+', '/tmp/X', s)
    return re.sub(r'\b\d+\.\d+ ?s\b', 'T', s)
na, nb = {p.name for p in a.iterdir()}, {p.name for p in b.iterdir()}
d = [n for n in sorted(na & nb) if norm(a / n) != norm(b / n)]
print(f"both {len(na & nb)}, only first {len(na - nb)}, only second {len(nb - na)}, texts differ {len(d)}")
for n in sorted(na - nb)[:20]: print("  only first", n)
for n in d[:int(sys.argv[3]) if len(sys.argv) > 3 else 30]: print("  differs", n)
