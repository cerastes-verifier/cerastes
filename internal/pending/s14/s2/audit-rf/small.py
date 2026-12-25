import sys, json, re, pathlib
A = pathlib.Path(__file__).parent; sys.path.insert(0, str(A)); sys.argv = ['x', '0', '0', '/tmp/claude-1000/s/679871887615/scratchpad/x']
from fuzz import *
(A / 's4').mkdir(exist_ok=True); hit = []
for l in open(A / 'fz/av.txt'):
    m = re.match(r'(f\d+) rc=3', l)
    if m:
        cl = json.loads((A / f'fz/a/{m.group(1)}.json').read_text())
        for ln in set(int(x) for x in re.findall(r'line (\d+): error #cerastes-internal', l)):
            q = (ln - 25) // 16; hit.append((size(cl[q][0]) + size(cl[q][1]), m.group(1), q))
hit.sort(); print(len(hit), hit[:8])
for _, f, q in hit[:8]:
    w, t = json.loads((A / f'fz/a/{f}.json').read_text())[q]
    (A / f's4/y{f}_{q}.c').write_text(head + FUN % (0, c(w), c(t)))
