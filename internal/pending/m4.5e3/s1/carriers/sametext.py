"""sametext.py NEW.vpr RUN.vpr...   every method of NEW stands, line for line, in one of the RUN files (the texts Silicon ran)."""
import sys, re
def methods(p):
    out, cur = {}, None
    for l in open(p).read().split('\n'):
        if l.startswith('method '):
            cur = re.sub(r'__\d+', '__N', l.split('(')[0][7:]); out[cur] = []
        elif l.startswith(('//', 'domain ', 'function ', 'field ', 'predicate ')):
            cur = None
        if cur is not None and l.strip():
            out[cur].append(re.sub(r'__\d+\b|__\d+(?=__)', '__N', l))
    return out
run = {}
for p in sys.argv[2:]:
    for k, v in methods(p).items():
        run.setdefault(k, []).append(v)
for k, v in methods(sys.argv[1]).items():
    print('  ', k, 'same' if v in run.get(k, []) else 'DIFFERS' if k in run else 'NOT RUN')
