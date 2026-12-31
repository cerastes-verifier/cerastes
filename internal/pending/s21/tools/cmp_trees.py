import sys
from pathlib import Path
a, b = Path(sys.argv[1]), Path(sys.argv[2])
fa = {str(p.relative_to(a)) for p in a.rglob('*') if p.is_file()}
fb = {str(p.relative_to(b)) for p in b.rglob('*') if p.is_file()}
d = sorted(f for f in fa & fb if (a/f).read_bytes() != (b/f).read_bytes())
print(f'{len(fa&fb)} common, {len(d)} differ, {len(fa-fb)} only in {a}, {len(fb-fa)} only in {b}')
for f in d: print('  ', f)
if len(sys.argv) > 3:
    for f in sorted(fb-fa): print('  new', f)
