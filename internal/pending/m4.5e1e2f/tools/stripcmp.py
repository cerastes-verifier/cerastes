"""Stripped comparison (plan section 8, Part W): base tree vs new tree of kept Viper.
usage: stripcmp.py <base_dir> <new_dir>   (both: <path>.vpr and <path>.vpr.map files, any depth)
- every base .vpr.map byte-identical in the new tree; every base entry present
- every base .vpr: identical, or identical after removing ' // cerastes:struct-types ...' to the end of a line
- every removed comment is on a line that is the head of a method (starts with 'method ' or 'function ' at col 0)
- files only in the new tree are listed apart."""
import re, sys
from pathlib import Path
base, new = Path(sys.argv[1]), Path(sys.argv[2])
STRIP = re.compile(r' // cerastes:struct-types [^\n]*')
def rel(root):
    return {p.relative_to(root).as_posix() for p in root.rglob('*') if p.is_file() and (p.name.endswith('.vpr') or p.name.endswith('.vpr.map'))}
b, n = rel(base), rel(new)
missing = sorted(b - n); added = sorted(n - b)
map_diff = []; vpr_ident = 0; vpr_witness = 0; vpr_other = []; non_head = []; maps = 0
for r in sorted(b & n):
    x = (base / r).read_bytes(); y = (new / r).read_bytes()
    if r.endswith('.vpr.map'):
        maps += 1
        if x != y: map_diff.append(r)
        continue
    if x == y: vpr_ident += 1; continue
    ys = STRIP.sub('', y.decode())
    if ys.encode() == x:
        vpr_witness += 1
        for line in y.decode().split('\n'):
            if ' // cerastes:struct-types ' in line and not (line.startswith('method ') or line.startswith('function ')):
                non_head.append((r, line[:100]))
    else:
        vpr_other.append(r)
print(f'base entries: {len([r for r in b if r.endswith(".vpr")])} .vpr, {maps} .map compared')
print(f'missing from new: {len(missing)}', missing[:10])
print(f'.map differences: {len(map_diff)}', map_diff[:10])
print(f'.vpr identical: {vpr_ident}; differ only by the witness comment: {vpr_witness}; differ otherwise: {len(vpr_other)}', vpr_other[:20])
print(f'witness comment on a line that is not a method/function head: {len(non_head)}', non_head[:5])
print(f'only in new: {len(added)}')
for a in added: print('  new', a)
sys.exit(1 if (missing or map_diff or vpr_other or non_head) else 0)
