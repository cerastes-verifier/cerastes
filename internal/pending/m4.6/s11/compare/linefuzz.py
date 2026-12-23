#!/usr/bin/env python3
"""linefuzz.py LANG SEED0 COUNT [--skip-known]: random files of line templates; EDG (compile mode), gcc-16, clang-21 markers; the model.
Every file is seeded: file k of language L is random.Random('L:k').  Writes fuzz/L/holes/*, fuzz/L/div-refused/* and a summary."""
import os, sys, random, threading, tempfile, json, time
from multiprocessing.pool import ThreadPool
import oracle, model

PIECES = ['0', '1', "'", "'", '"', '"', '/*', '/*', '*/', '//', '<', '>', '#', '##', '%:', '\\', '\\\n', '\\ \n', '\\\r\n', '\\\f\n', '\r', '\r\n',
          '\0', '\f', '\v', ' ', ' ', ' ', ' ', '\t', 'é', '×', '\u00a0', '\u3000', '\u2028', '\ufeff', '\u200b', '\x01', '\x1a', '\x7f',
          '\\u00e9', '\\u00d7', '$', '_', 'a', 'x', 'e', 'p', 'R"(', ')"', 'R"x(', ')x"', 'R"', '(', ')', 'L', 'u8', 'u', 'U', 'R', 'LR', '.', '1e+', '0x',
          "'a'", '"a"', '<a//b>', '<a/*b>', '"a\\"', '"a//b"', "1'0", "0'", "'0", 'include', 'define', 'warning', 'error', 'mark', 'pragma', '??/', '??=', '??\'',
          '@', '`', ':', '::', '+', '-', '=', '?', '{', '}', '[', ']', ';', ',', '\\"', "\\'", 'if', 'endif', '1.', '.1', '<:', ':>', '<%', '%>', '<=', '->', '0$', 'e+']
DIRS = ['include', 'include_next', 'import', 'define X', 'define', 'undef X', 'line 5', 'line', 'error', 'warning', 'pragma', 'pragma mark', 'pragma region',
        'pragma foo', 'pragma GCC dependency', 'pragma clang foo', 'pragma once', 'pragma message', 'pragma comment', 'ident', 'sccs', 'assert', 'unassert', 'embed',
        'if', 'ifdef', 'ifndef', 'elif', 'elifdef', 'elifndef', 'else', 'endif', 'foo', '', '33', 'include x', 'include_', 'if 1\'0', 'elif 1\'0 ||']
HASH = ['#', '#', '#', '#', '%:', ' # ', '/**/#', '#/**/', '\t#']

def junk(r, lo=1, hi=6):
    return ''.join(r.choice(PIECES) for _ in range(r.randint(lo, hi)))

def gen(lang, k):
    r = random.Random('%s:%d' % (lang, k))
    out = []
    m = [0]
    def marker(tail=''):
        m[0] += 1
        out.append('int M_%d = %d;%s' % (m[0], m[0], tail))
    def used():
        m[0] += 1
        out.append('#ifdef D_%d\nint U_%d = 1;\n#endif' % (r.randint(1, 3), m[0]))
    def skipped():
        out.append(r.choice(['#if 0', '#if 0', '#if 0', '#ifdef NOPE', '#if 1\n#else']))
        for _ in range(r.randint(1, 3)):
            x = r.random()
            if x < 0.55:
                dn = r.choice(DIRS)
                out.append(r.choice(HASH) + dn + r.choice(['', ' ', ' ']) + junk(r))
                if dn.split(' ')[0] in ('if', 'ifdef', 'ifndef'):
                    out.append('#endif')
            elif x < 0.9:
                out.append(junk(r, 1, 7))
            else:
                out.append(r.choice(['#define D_%d' % r.randint(1, 3), '*/', ')"', '//*/', '//)"', '/**/']))
        out.append('#endif')
        if r.random() < 0.5: out.append(r.choice(['//*/', '//)"', '//)x"', '#if 0\n*/\n#endif', '//)"']))
    def live():
        x = r.randint(0, 11)
        if x == 0: out.append(r.choice(HASH) + r.choice(['warning', 'pragma mark', 'pragma region', 'pragma foo', 'pragma clang foo', 'pragma message',
                                                          'pragma GCC dependency "h1"', 'pragma comment', 'pragma']) + r.choice(['', ' ', ' ']) + junk(r))
        elif x == 1: out.append(r.choice(HASH) + r.choice(['define X', 'define F(a)', 'undef Y', 'line 7', 'ident', 'define', 'pragma GCC diagnostic ignored']) + r.choice(['', ' ', ' ']) + junk(r))
        elif x == 2: out.append(r.choice(HASH) + 'include ' + r.choice(['"h1"', '<stddef.h>', '"a//b"', '"h/*x"', '"a\\"b"']) + r.choice(['', ' ', ' ']) + junk(r, 0, 4))
        elif x == 3: marker(' //' + junk(r))
        elif x == 4: marker(' /*' + junk(r) + '*/' + junk(r, 0, 2))
        elif x == 5: out.append('const char *s_%d = %s;' % (len(out), r.choice(['"%s"', "\"\" %s", 'R"(%s)"', 'R"x(%s)x"', '"" /*%s*/']) % junk(r, 0, 4)))
        elif x == 6: out.append(r.choice(['#if 1 ', "#if 1'0 ", '#ifndef NOPE ']) + junk(r, 0, 4)); marker(); out.append(r.choice(['#endif', '#endif //', '#endif ' + junk(r, 0, 3)]))
        elif x == 7: out.append('#if 0\n#elif ' + r.choice(['1 ', "1'0 "]) + junk(r, 0, 4)); marker(); out.append('#endif')
        elif x == 8: out.append(junk(r) if r.random() < 0.3 else r.choice(['', '/* */', 'extern int v;']))
        elif x == 9: out.append(r.choice(['//*/', '//)"', '//)x"', '#if 0\n*/\n#endif', '//)"', '/**/', '//)"']))
        elif x == 10: out.append('#define D_%d %d' % (r.randint(1, 3), r.randint(1, 9)))
        else: out.append('// ' + junk(r))
    if r.random() < 0.05: out.append('#!' + junk(r))
    n = r.randint(3, 8)
    for _ in range(n):
        x = r.random()
        if x < 0.45: skipped()
        elif x < 0.8: live()
        else: marker()
        if r.random() < 0.45: marker()
        if r.random() < 0.3: out.append(r.choice(['//*/', '//)"', '//)x"', '#if 0\n*/\n#endif', '//)"']))
    used()
    marker()
    nl = '\r\n' if r.random() < 0.05 else '\n'
    return (nl.join(out) + nl).encode('utf-8')

HEADERS = {'h1': 'M_901', 'a//b': 'M_902', 'h/*x': 'M_903', 'a\\': 'M_904', 'a\\"b': 'M_905'}
def setup(d):
    for n, v in HEADERS.items():
        p = os.path.join(d, n)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w').write('#ifndef G_%s\n#define G_%s\nint %s = 1;\n#endif\n' % (v, v, v))

def main():
    lang, s0, count = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
    base = os.path.abspath('fuzz/' + lang)
    for sub in ('holes', 'div-refused', 'nondiv', 'tmp'):
        os.makedirs(os.path.join(base, sub), exist_ok=True)
    ext = 'c' if lang == 'c' else 'cpp'
    local = threading.local()
    def one(k):
        d = getattr(local, 'd', None)
        if d is None:
            d = local.d = os.path.join(base, 'tmp', str(threading.get_ident())); os.makedirs(d, exist_ok=True); setup(d)
        data = gen(lang, k)
        p = os.path.join(d, 't.' + ext)
        open(p, 'wb').write(data)
        try:
            t = oracle.three(p, d)
        except Exception as e:
            return k, 'error:' + type(e).__name__
        if t[0] is None: return k, 'edg-rej'
        ref = model.check(data, lang == 'cpp')
        dv = oracle.divergent(t)
        if dv:
            sub = 'holes' if ref is None else 'div-refused'
            open(os.path.join(base, sub, '%d.%s' % (k, ext)), 'wb').write(data)
            return k, 'HOLE' if ref is None else 'div-refused:' + ref[0][:3]
        if t[1] is None and t[2] is None: return k, 'natives-rej'
        if k % 7 == 0: open(os.path.join(base, 'nondiv', '%d.%s' % (k, ext)), 'wb').write(data)
        return k, 'same-acc' if ref is None else 'same-refused'
    stats = {}
    t0 = time.time()
    with ThreadPool(3) as pool:
        for n, (k, v) in enumerate(pool.imap_unordered(one, range(s0, s0 + count), chunksize=4)):
            stats[v] = stats.get(v, 0) + 1
            if n % 2000 == 1999 or n == count - 1:
                json.dump({'lang': lang, 'seed0': s0, 'done': n + 1, 'stats': stats, 'secs': time.time() - t0}, open(os.path.join(base, 'summary.%d.json' % s0), 'w'), indent=1)
    print(lang, s0, count, stats)

if __name__ == '__main__':
    main()
