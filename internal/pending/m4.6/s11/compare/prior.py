import sys, os, json
exec(open(os.path.dirname(os.path.abspath(__file__)) + '/drv.py').read())
import linefuzz
D = B + '/il-analyst-679b'
files = []
dirs = set()
for root, _, fs in os.walk(D + '/prior'):
    for f in fs:
        if f.endswith(('.c', '.cpp')) and not f.endswith('.int.c') and not f.startswith('edg.'):
            files.append(os.path.join(root, f))
            if '/fuzz/' in root or '/gen2/' in root: dirs.add(root)
for d in dirs: linefuzz.setup(d)
files.sort()
tmp = D + '/ptmp'; os.makedirs(tmp, exist_ok=True)
def f(p):
    td = tmp + '/' + str(threading.get_ident()); os.makedirs(td, exist_ok=True)
    try:
        v, out = c1(p, td)
        amb = 'ambiguous_source_text' in v
        if v not in ('THROUGH', 'nothing') and not amb and not v.startswith(('fe#', 'other')):
            pass
        t = oracle.three(p, td)
        e = etokens(p, td)
        return p, v, t, oracle.divergent(t), oracle.divergent(e), [None if x is None else len(x) for x in e], out[:600]
    except Exception as ex:
        return p, 'EXC ' + repr(ex), (None,)*3, False, False, [], ''
res = []
with ThreadPool(2) as pool:
    for n, r in enumerate(pool.imap_unordered(f, files, chunksize=2)):
        res.append(r)
        if n % 250 == 0:
            print(n, len(files), flush=True); json.dump(res, open(D + '/prior.json', 'w'))
json.dump(res, open(D + '/prior.json', 'w'))
print('done', len(res))
