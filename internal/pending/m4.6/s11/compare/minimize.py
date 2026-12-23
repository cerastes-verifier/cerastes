#!/usr/bin/env python3
"""minimize.py FILE...: smallest file that stays divergent AND accepted by the model (lines, then characters)."""
import sys, os, tempfile
import oracle, model, linefuzz
d = os.path.abspath(tempfile.mkdtemp(dir='.'))
linefuzz.setup(d)

def bad(data, ext):
    p = os.path.join(d, 'm.' + ext)
    open(p, 'wb').write(data)
    if model.check(data, ext == 'cpp') is not None: return None
    t = oracle.three(p, d)
    return t if oracle.divergent(t) else None
def ddmin(items, join, ext):
    n = max(1, len(items) // 2)
    while True:
        i = 0; changed = False
        while i < len(items):
            c = items[:i] + items[i + n:]
            if bad(join(c), ext): items = c; changed = True
            else: i += n
        if not changed:
            if n == 1: return items
            n //= 2
def minimize(data, ext):
    lines = ddmin(data.split(b'\n'), b'\n'.join, ext)
    text = b'\n'.join(lines).decode('utf-8', 'surrogateescape')
    chars = ddmin(list(text), lambda c: ''.join(c).encode('utf-8', 'surrogateescape'), ext)
    return ''.join(chars).encode('utf-8', 'surrogateescape')
if __name__ == '__main__':
    for f in sys.argv[1:]:
        ext = f.rsplit('.', 1)[1]
        data = open(f, 'rb').read()
        if not bad(data, ext):
            print(f, 'not (any longer) divergent and accepted'); continue
        m = minimize(data, ext)
        t = bad(m, ext)
        out = f + '.min.' + ext
        open(out, 'wb').write(m)
        print(out, repr(m), 'edg,gcc,clang =', t)
