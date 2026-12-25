import sys, json, pathlib
A = pathlib.Path(__file__).parent; sys.path.insert(0, str(A)); sys.argv = ['x', '0', '0', '/tmp/claude-1000/s/679871887615/scratchpad/x']
from fuzz2 import *
(A / 's2').mkdir(exist_ok=True)
for f, q in ((0, 0), (3, 1), (7, 2), (12, 3), (21, 4), (33, 5)):
    w, t = json.loads((A / f'fz/b/f{f}.json').read_text())[q]
    (A / f's2/z{f}_{q}.c').write_text(head + FUN % (0, c(w), c(t)))
