#!/usr/bin/env python3
"""gen3.py SECONDS SEED THREADS: gen2's matrices and random files plus the new shapes, against the frozen c1 itself (no model).
Every file: c1's hook, then the three compile-mode markers.  HOLE = the markers diverge and c1 lets the file through.
Over-refusals: the three accept and agree, c1 says ambiguous_source_text (counted by clause)."""
import os, sys, random, threading, json, time, re
from multiprocessing.pool import ThreadPool
exec(open(os.path.dirname(os.path.abspath(__file__)) + '/drv.py').read())
import gen2, linefuzz

NEW = ['x /*\n*/ #', '/*\n*/ #', 'R"(\n)" #', '*/ #else', '*/ #endif', "'e+", "1'e+", "1'p-", "'e+'", '%', ':', '%', ':', '%:', '##', '%:%:', 'CAT(%, :)', 'CAT(', ',', ')', '<%', '%>', '<a\\>b>', '"a\\>b"', '/*\n*/',
       '/*\n', '\n*/', ' x /*\n*/ ', '\\\n#', 'cpu(x86_64)', '#cpu', "'e'", "0'e", "'R\"(", 'R"(', "'a'", '.e+', 'e+', '.', "'", "0x1'p+", '\\\n', '*', '/', ' /*', '//', '\n#else\n', '\n', ' ']
gen2.PIECES = gen2.PIECES + NEW * 3
gen2.PROBES = gen2.PROBES + [' /*\n*/ #else', "'e+'/*'", " 1'e+'/*'", ' %:', ' x /*\n*/ # ', "1'e+R\"(", ' <a\\>b> /*', ' "a\\>b" /*', ' /*\n*/']
SPL = ['\\\n', '\\ \n', '\\\r\n', '\\\t\n', '\\\f\n', '\\\v\n', '\\ \r\n']
PREFIX_CAT = '#define CAT(a, b) a##b\n#define XCAT(a, b) CAT(a, b)\n'

def hashy(r):
    m = []
    for k in range(r.randint(1, 3)):
        pre = r.choice(['', '', 'x', 'x', '"a"', "'a'", '#define A', '#if 1', '#if 0', '#warning', '#error', '#pragma mark', '#pragma foo', '#include <a>', '#include "h1"', '/**/', '#line 5', '#', '1', '##', '%:', ';', '#undef Z', '#ifdef Z', '#else', '#endif', 'R', 'x //'])
        op, cl = r.choice([('/*', '*/'), ('/*', '*/'), ('/*', '*/'), ('R"(', ')"'), ('/*/', '*/'), ('"', '"'), ("'", "'"), ('//', ''), ('(', ')')])
        d = r.choice(['#else', '#endif', '#elif 1', '#else', '%:else', '%:endif', '# else', '#/**/else', '##', '#define D_1 1', '# /*\n*/ else', '/**/#else', 'else', '#if 0', '#if 1'])
        gap = r.choice([' ', ' ', '', '\n', ' \\\n', '\\\n ', ' /**/ ', ' /*\n*/ ', '\n/*\n*/', '\\\n'])
        body = pre + r.choice([' ', ' ', '', '\\\n']) + op + r.choice(['', '\n', '\n', '\n\n', ' y\n', '\\\n']) + cl + gap + d + r.choice(['', ' /*', ' x', " '", ''])
        head = r.choice(['#if 0\n', '#if 0\n', '#if 1\n', '', '#ifdef NOPE\n'])
        tail = 'int M_%d = %d;\n' % (k + 10, k + 10) + ('#endif\n' if head else '')
        if r.random() < 0.3:
            tail += '#endif\n'
        m.append(head + body + '\n' + tail + r.choice(['//*/\n', '#if 0\n*/\n#endif\n', '', '//)"\n']))
    return ''.join(m) + 'int M_7 = 7;\n'

def cond(r):
    T = ['#', '%:', 'CAT(%, :)', 'CAT(% , :)', 'XCAT(%, :)', 'H', 'H', 'cpu', '(x86_64)', '(', ')', '!', '||', '&&', '1', '0', 'machine', '(unix)', 'system', '%', ':', '##', 'CAT(#, x)', '%%:', ' ', ' ', '/**/', '\\\n', '<:', '%>', '?', 'defined', '-', '+', "1'0", "'a'", "'e+", '1e+', 'x', ',']
    out = PREFIX_CAT
    for k in range(r.randint(1, 2)):
        if r.random() < 0.6:
            out += r.choice(['#define H ', '#define H ', '#define H() ', '#define H(x) x ', '%:define H ']) + ''.join(r.choice(T) + r.choice(['', ' ']) for _ in range(r.randint(1, 4))) + '\n'
        out += r.choice(['#if ', '#if ', '#if 0\n#elif ', '#if !']) + ''.join(r.choice(T) + r.choice(['', ' ']) for _ in range(r.randint(1, 6))) + '\nint M_%d = %d;\n#endif\n' % (k + 20, k + 20) + 'int M_%d = %d;\n#undef H\n' % (k + 30, k + 30)
    return out

def splices(r, a):
    for _ in range(r.randint(1, 4)):
        i = r.randrange(len(a) + 1)
        a = a[:i] + r.choice(SPL) + a[i:]
    return a

def make(seed, k):
    r = random.Random('%d:%d' % (seed, k))
    x = k % 8
    if x in (0, 1, 2): a, kind = gen2.matrix(r), 'matrix'
    elif x in (3, 4): a, kind = gen2.rnd(r), 'random'
    elif x in (5, 6): a, kind = hashy(r), 'hashy'
    else: a, kind = cond(r), 'cond'
    if r.random() < 0.15: a, kind = splices(r, a), kind + '+splice'
    lang = 'c' if (k // 8) % 2 else 'cpp'
    return a, kind.split('+')[0], lang

CLAUSE = [('only some of them open', '(1) line end read two ways'), ('carriage return', '(3) CR'), ('null character', '(3) NUL'), ('does not close on its line', '(2) floor comment'),
          ('a backslash on an', '(2) floor backslash'), ('universal character name', '(4a) UCN'), ('no UTF-8', '(4a) bad UTF-8'), ('the character U+', '(4a) character'), ('closing quote of a literal', '(4b) after literal'),
          ('right after a number', '(4b) after number'), ('no delimiter', '(4c)'), ('digit separator (the front end goes on', '(4d)'), ('first token of its line after a comment', '(5)'),
          ('elifdef', '(6) elifdef'), ('`#` token in a condition', '(6) # token'), ('paste that forms', '(6) paste'), ('`%` that no operand', '(6) %')]

def clauses(out):
    r = set()
    for l in out.split('\n'):
        if '#cerastes-ambiguous_source_text' in l:
            r.add(next((c for s, c in CLAUSE if s in l), '?'))
    return sorted(r)

def main():
    secs, seed, threads = float(sys.argv[1]), int(sys.argv[2]), int(sys.argv[3])
    base = os.path.abspath('gen3')
    for sub in ('holes', 'tmp', 'over', 'masked'):
        os.makedirs(os.path.join(base, sub), exist_ok=True)
    t0 = time.time(); lock = threading.Lock(); stats = {}; over = {}; nxt = [0]
    def work(w):
        d = os.path.join(base, 'tmp', '%d_%d' % (seed, w)); os.makedirs(d, exist_ok=True); linefuzz.setup(d)
        while time.time() - t0 < secs and not os.path.exists(os.path.join(base, 'stop')):
            with lock:
                k = nxt[0]; nxt[0] += 1
            a, kind, lang = make(seed, k)
            data = a.encode('utf-8')
            p = os.path.join(d, 't.' + lang)
            open(p, 'wb').write(data)
            try:
                v, out = c1(p, d)
                t = oracle.three(p, d)
            except Exception as e:
                v, out, t = 'EXC', repr(e), (None, None, None)
            amb = 'ambiguous_source_text' in v
            if t[0] is None: res = 'edg-rej'
            elif t[1] is None and t[2] is None: res = 'natives-rej'
            elif oracle.divergent(t):
                if v in ('THROUGH', 'nothing'):
                    res = 'HOLE'
                    open(os.path.join(base, 'holes', '%d_%d.%s' % (seed, k, lang)), 'wb').write(data)
                elif amb: res = 'div refused-ambiguous'
                else:
                    res = 'div refused-other ' + v
                    open(os.path.join(base, 'masked', '%d_%d.%s' % (seed, k, lang)), 'wb').write(data)
            elif amb:
                res = 'same ambiguous'
                key = ' + '.join(clauses(out))
                with lock:
                    over[key] = over.get(key, 0) + 1
                    if over[key] <= 25:
                        open(os.path.join(base, 'over', '%d_%d.%s' % (seed, k, lang)), 'wb').write(data)
            elif v in ('THROUGH', 'nothing'): res = 'same through'
            else: res = 'same other'
            with lock:
                key = lang + ' ' + res; stats[key] = stats.get(key, 0) + 1
                stats[lang + ' kind ' + kind] = stats.get(lang + ' kind ' + kind, 0) + 1
                if k % 500 == 0:
                    json.dump({'seed': seed, 'files': nxt[0], 'secs': time.time() - t0, 'stats': stats, 'over': over}, open(os.path.join(base, 'summary.%d.json' % seed), 'w'), indent=1, sort_keys=True)
    with ThreadPool(threads) as pool:
        pool.map(work, range(threads))
    json.dump({'seed': seed, 'files': nxt[0], 'secs': time.time() - t0, 'stats': stats, 'over': over}, open(os.path.join(base, 'summary.%d.json' % seed), 'w'), indent=1, sort_keys=True)

if __name__ == '__main__':
    main()
