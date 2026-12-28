"""cmpvpr.py <a> <b>: Viper and map files of two regenerations: identical, changed, only in one.  The paths of this worktree and of a checkout under S
(S/<name>-wt) are normalized first."""
import sys, re
from pathlib import Path
a,b=Path(sys.argv[1]),Path(sys.argv[2])
fa={str(p.relative_to(a)) for p in a.rglob('*') if p.is_file()}; fb={str(p.relative_to(b)) for p in b.rglob('*') if p.is_file()}
ROOTS=re.compile(rb'/home/matt/Documents/cerastes/cerastes/\.claude/worktrees/s18/(build/s18/s2/[A-Za-z0-9_.-]+-wt/)?')
def text(p): return ROOTS.sub(b'W/',p.read_bytes())
ch=sorted(f for f in fa&fb if text(a/f)!=text(b/f))
print(f"both {len(fa&fb)}, changed {len(ch)}, only first {len(fa-fb)}, only second {len(fb-fa)}")
def tests(s): return sorted({re.sub(r'\.(c23|c\+\+20|c17|c11)?\.?(vpr)(\.map)?$','',f) for f in s})
for n,s in (('CHANGED',ch),('ONLY FIRST',fa-fb),('ONLY SECOND',fb-fa)):
    t=tests(s); print(n,len(t)); [print('  ',x) for x in t[:60]]
