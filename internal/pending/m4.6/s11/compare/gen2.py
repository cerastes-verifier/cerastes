#!/usr/bin/env python3
"""gen2.py SECONDS SEED: glued-piece matrices (context x piece x piece x probe, sampled) and high-yield random files.  Only
files the model ACCEPTS are compiled (a refused file cannot be a hole).  Holes in gen2/holes/, counts in gen2/summary.json."""
import os, sys, random, threading, json, time, re
from multiprocessing.pool import ThreadPool
import oracle, model, linefuzz

PIECES = ['0', '1', '1.', '.5', '1e+', '0x1p-', "1'0", "0'", "'0", '0x', "'", '"', "''", "'a'", '"a"', "L'a'", 'u8""', 'u8', 'u', 'U', 'L', 'R', 'LR', 'u8R', 'UR', 'uR',
          'R"(', ')"', 'R"x(', ')x"', 'R""', 'R"a(', '/*', '*/', '//', '<', '>', '<a>', '<a//b>', '<a/*b>', '"a//b"', '"a/*"', '"h1"', '"a\\b"', '(', ')', '.', ':', '::', '+', '-', 'e', 'E', 'p', 'P',
          '#', '##', '%:', '%:%:', '<:', ':>', '<%', '%>', '<::', '??=', '??/', '??\'', '$', '_', '_x', 'a', 'x', 'sv', 's', 'if', 'include', 'define', 'warning', 'error', 'mark', 'pragma', 'endif', 'else', 'elif',
          'é', '×', '\u00a0', '\u3000', '\u2028', '\ufeff', '\u200b', '\u0301', '\uff11', '\U0001f600', '\\u00e9', '\\u00d7', '\\U000000e9', '\\u{e9}', '\\N{NO-BREAK SPACE}',
          '\\', '\\"', "\\'", '\\\n', '\\ \n', '\\\r\n', '\r\n', '\f', '\v', ' ', ' ', ' ', '\t', '\x01', '\x1a', '\x7f', '@', '`', ',', ';', '=', '!', '&', '|', '^', '~', '?', '%', '{', '}', '[', ']']
PROBES = ['', '', ' /*', '/*', 'R"(', ' R"(', '"("', "'0 /* '", "1'0 /* '", " 1'0 /* '", " <a//b> /*", '<a//b> /*', "'", '"', " '/*'", ' "/*"', "'/*", '"/*', ' //*', '1/*', "0'/*'", " '0 /*", '.1\'0 /*', ' x /*', ' y R"(']
CTX = [('#if 0\n', '#endif\n'), ('#if 0\n', '#endif\n'), ('#if 0\n', '#endif\n')]
for d in ['#include', '#include_next', '#import', '#include <stddef.h>', '#include "h1"', '#define', '#define D_9', '#define F(a)', '#undef', '#undef Z', '#line', '#line 5', '#error', '#warning', '#pragma', '#pragma mark', '#pragma region', '#pragma foo', '#pragma GCC dependency', '#pragma GCC dependency "h1"', '#pragma message', '#pragma clang foo', '#ident', '#ident "a"', '#sccs', '#assert', '#unassert', '#embed', '#if', '#if 1', '#if 0', '#ifdef', '#ifdef Z', '#ifndef Z', '#elif', '#elif 1', '#else', '#endif', '#', '# 33', '%:', '%:include', '#foo']:
    for skip in (True, False):
        if d.startswith('#if'):
            pre, post = '', '#endif\n'
        elif d.startswith(('#elif', '#else')):
            pre, post = '#if 1\n', '#endif\n'
        elif d == '#endif':
            pre, post = '#if 1\n', ''
        else:
            pre, post = '', ''
        if skip: pre, post = '#if 0\n' + pre, post + '#endif\n'
        CTX.append((pre + d, post))
TAIL = 'int M_1 = 1;\n//*/\n//)"\n//)x"\n#if 0\n*/\n#endif\nint M_2 = 2;\n//)"\nint M_3 = 3;\n'

def matrix(r):
    pre, post = r.choice(CTX)
    mid = r.choice(['', ' ', ' ']) + r.choice(PIECES) + r.choice(PIECES)
    if r.random() < 0.35: mid += r.choice(PIECES)
    mid += r.choice(PROBES)
    if r.random() < 0.3: mid += r.choice([' ', '']) + r.choice(PIECES)
    return pre + mid + '\n' + post + TAIL

def rnd(r):
    out = []; m = 0
    for _ in range(r.randint(1, 3)):
        pre, post = r.choice(CTX)
        body = ''
        for _ in range(r.randint(1, 3)):
            body += ''.join(r.choice(PIECES) for _ in range(r.randint(1, 3))) + r.choice(PROBES) + r.choice(['', '\n', '\n'])
        m += 1
        sep = ' ' if not pre.endswith('\n') else ''
        out.append(pre + sep + body + '\n' + post + 'int M_%d = %d;\n' % (m, m) + r.choice(['//*/\n', '//)"\n', '#if 0\n*/\n#endif\n', '//)"\n', '']))
    out.append('int M_7 = 7;\n//*/\n//)"\n#if 0\n*/\n#endif\nint M_8 = 8;\n')
    return ''.join(out)

def main():
    secs, seed = float(sys.argv[1]), int(sys.argv[2])
    base = os.path.abspath('gen2')
    for sub in ('holes', 'tmp', 'div-refused'):
        os.makedirs(os.path.join(base, sub), exist_ok=True)
    t0 = time.time()
    lock = threading.Lock()
    stats = {}
    nxt = [0]
    def work(w):
        d = os.path.join(base, 'tmp', str(w)); os.makedirs(d, exist_ok=True); linefuzz.setup(d)
        def enough():
            return all(sum(v for kk, v in stats.items() if kk.startswith(l + ' ') and kk.endswith('same')) >= 3200 for l in ('c', 'cpp'))
        while time.time() - t0 < secs and not enough():
            with lock:
                k = nxt[0]; nxt[0] += 1
            r = random.Random('%d:%d' % (seed, k))
            a = matrix(r) if k % 3 else rnd(r)
            kind = 'matrix' if k % 3 else 'random'
            lang = 'c' if (k // 3) % 2 else 'cpp'
            data = a.encode('utf-8')
            ref = model.check(data, lang == 'cpp')
            if ref is not None:
                key = (lang, kind, 'model-refused')
            else:
                p = os.path.join(d, 't.' + lang)
                open(p, 'wb').write(data)
                try: t = oracle.three(p, d)
                except Exception as e: t = (None, None, None)
                if t[0] is None: key = (lang, kind, 'edg-rej')
                elif t[1] is None and t[2] is None: key = (lang, kind, 'natives-rej')
                elif oracle.divergent(t):
                    key = (lang, kind, 'HOLE')
                    open(os.path.join(base, 'holes', '%d_%d.%s' % (seed, k, lang)), 'wb').write(data)
                else: key = (lang, kind, 'all-accept-same')
            with lock:
                key = ' '.join(key); stats[key] = stats.get(key, 0) + 1
                if k % 500 == 0:
                    json.dump({'seed': seed, 'files': nxt[0], 'secs': time.time() - t0, 'stats': stats}, open(os.path.join(base, 'summary.%d.json' % seed), 'w'), indent=1, sort_keys=True)
    with ThreadPool(2) as pool:
        pool.map(work, range(2))
    json.dump({'seed': seed, 'files': nxt[0], 'secs': time.time() - t0, 'stats': stats}, open(os.path.join(base, 'summary.%d.json' % seed), 'w'), indent=1, sort_keys=True)

if __name__ == '__main__':
    main()
