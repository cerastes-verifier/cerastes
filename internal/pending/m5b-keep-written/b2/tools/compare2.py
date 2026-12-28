# compare2.py <base> <new>: the regenerated Viper files and maps of two proofs, every cerastes worktree's path read as one word (a baseline can read vlibc from another worktree).
import re, sys
from pathlib import Path
S = Path(__file__).resolve().parents[1]
R = re.compile(rb"/home/matt/Documents/cerastes/cerastes(/\.claude/worktrees/[a-z0-9.-]+)?(/build/m5b-keep-written/b2/[a-z0-9-]+)?(?=/)")
def load(n):
    d = S / "proof" / n / "vpr"
    return {p.relative_to(d).as_posix(): R.sub(b"<R>", p.read_bytes()) for p in d.rglob("*") if p.is_file() and p.name not in (".regen.lock", "MANIFEST")}
a, b = load(sys.argv[1]), load(sys.argv[2])
d = sorted(k for k in a.keys() & b.keys() if a[k] != b[k])
print(f"both {len(a.keys() & b.keys())}, differ {len(d)}, only base {len(a.keys() - b.keys())}, only new {len(b.keys() - a.keys())}")
for k in d + sorted(a.keys() ^ b.keys()):
    print("  ", k)
