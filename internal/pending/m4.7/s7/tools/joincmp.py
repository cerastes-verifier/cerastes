"""joincmp.py <base vpr> <ours vpr> <s13 vpr> <joined vpr>: every joined file must be what one side alone gives: S13's where S13 differs from the base or adds it, ours where we do, the base's elsewhere."""
import sys, filecmp
from pathlib import Path
B, O, T, J = map(Path, sys.argv[1:5]); SKIP = {'.regen.lock', 'MANIFEST'}
f = lambda r: {str(p.relative_to(r)) for p in r.rglob('*') if p.is_file() and p.name not in SKIP}
fb, fo, ft, fj = f(B), f(O), f(T), f(J); same = lambda a, b, n: filecmp.cmp(a / n, b / n, shallow=False)
c = dict(base=0, ours=0, s13=0); bad = []
for n in sorted(fj):
    if n in fb:
        ot = n in fo and not same(B, O, n); tt = n in ft and not same(B, T, n)
        if ot and tt: bad.append(('BOTH CHANGED', n)); continue
        want = O if ot else T if tt else B; k = 'ours' if ot else 's13' if tt else 'base'
    elif n in ft and n in fo: bad.append(('ADDED BY BOTH', n)); continue
    elif n in ft: want, k = T, 's13'
    elif n in fo: want, k = O, 'ours'
    else: bad.append(('NEW IN JOINED ONLY', n)); continue
    if same(want, J, n): c[k] += 1
    else: bad.append((f'DIFFERS FROM {k}', n))
gone = sorted((fb | fo | ft) - fj); why = [n for n in gone if (n in fb and (n not in fo or n not in ft))]
print('joined files', len(fj), 'as in the base', c['base'], 'as ours', c['ours'], 'as S13 alone', c['s13'], 'problems', len(bad)); [print('  ', *x) for x in bad]
print('missing in joined', len(gone), 'of them gone on one side too', len(why)); [print('   MISSING', n) for n in gone if n not in why][:20]
