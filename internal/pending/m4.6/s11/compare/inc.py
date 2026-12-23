import sys, os
exec(open(os.path.dirname(os.path.abspath(__file__)) + '/drv.py').read())
tmp = tempfile.mkdtemp(dir=B + '/il-analyst-679b')
fs = []
for root, _, names in os.walk(B + '/il-analyst-679b'):
    if '/gen3' in root or '/sys' in root: continue
    for n in names:
        if n.endswith(('.c', '.cpp')) and not n.endswith('.int.c') and not n.startswith(('edg.', 't.')):
            p = os.path.join(root, n)
            if b'cerastes' in open(p, 'rb').read(): fs.append(p)
cnt = {}
for p in sorted(fs):
    try:
        t = oracle.three(p, tmp); e = etokens(p, tmp)
        dv = oracle.divergent(t) or oracle.divergent(e)
        v = c1(p, tmp)[0]
    except Exception as ex:
        dv, v = False, 'EXC'
    k = (dv, v, t[0] is None and 'edgrej' or '')
    cnt[k] = cnt.get(k, 0) + 1
    if dv and v in ('THROUGH', 'nothing'): print('THROUGH-DIVERGENT', p.split('679b/')[1], t, e[0] != e[1], e[0] != e[2])
print(len(fs), 'files with <cerastes.h> or a cerastes attribute')
for k, n in sorted(cnt.items(), key=str): print(k, n)
