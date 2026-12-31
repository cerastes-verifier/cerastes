import sys, collections
from pathlib import Path
S = Path(__file__).resolve().parent
args = sys.argv[1:]; sys.argv = sys.argv[:1]
ns = {}
src = (S / 'classify.py').read_text()
exec(src[:src.index('def main():')].replace('KIND = sys.argv[1]', f"KIND = '{args[0]}'"), ns)
c = collections.Counter()
for l in Path(args[1]).read_text().splitlines():
    why, f, own, v, *_ = l.split('\t')
    if v in ('ABSENT-IN-JOIN', 'RESIDUE'):
        continue
    owners = own.split(',')
    j, jm = ns['pair'](ns['JD'], f)
    if len(owners) >= 2:
        c['two owners: ' + '+'.join(sorted(owners))] += 1
        continue
    x = owners[0]; t = ns['pair'](ns['SIDES'][x], f)[0]
    cur, m, did = j, jm, []
    for row, tool in ns['TOOLS']:
        if row == x:
            continue
        nt, nm, _ = ns['chain'](cur, m, {r for r, _t in ns['TOOLS'] if r != row}, t)
        if nt != cur:
            did.append(row)
        cur, m = nt, nm
    c[f'{x} program changed by ' + '+'.join(sorted(did))] += 1
for k, n in sorted(c.items()):
    print(n, k)
