import sys, collections
sys.argv = ['x', 'rows.txt', 'cmp0']
import compare
from concurrent.futures import ThreadPoolExecutor
rows = compare.parse('rows.txt')
text = {n: (k, t) for n, _, k, t in rows}
jobs = [(lib, name, cmd, opt) for lib, rs in compare.READERS.items() for name, cmd in rs for opt in ('-O0', '-O2')]
with ThreadPoolExecutor(6) as ex:
    res = dict(zip([(j[0], j[1] + j[3]) for j in jobs], ex.map(lambda j: compare.native(rows, *j), jobs)))
for lib, rs in compare.READERS.items():
    names = [n + o for n, _ in rs for o in ('-O0', '-O2')]
    ids = [n for n, libs, k, _ in rows if k not in ('include', 'decl') and lib in libs]
    d = [n for n in ids if len({res[(lib, r)][0].get(n) for r in names}) > 1]
    print(lib, len(ids), 'differ', len(d), 'dropped per reader', {r: len(res[(lib, r)][1]) for r in names})
    for n in d[:40]:
        print(' ', n, *text[n], {r: res[(lib, r)][0].get(n) for r in names})

import json
json.dump({f'{k[0]}/{k[1]}': v[0] for k, v in res.items()}, open('cmp0/values.json', 'w'))
