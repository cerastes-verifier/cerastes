#!/usr/bin/env python3
"""Generated check of the shared reader (report 3, job 3).
usage: readergen.py gen   N   [seed]     -> $G/shapes.json (shapes whose name a native shows live)
       readergen.py check CERASTES_BIN   -> runs the hook on every live shape, writes $G/result.<tag>.txt
Shapes: DROP(A) NAME DROP(B) around a live __COUNTER__ (statement) or __OPTIMIZE__ (in an #if), A and B built from
quote, number, $, UTF-8, UCN, raw-string, comment and splice pieces. Natives: gcc-16 and clang-21 (C23) and g++-16, clang++-21 (C++20).
"live": for __COUNTER__ the -E output holds `int a = 0 ;` (the name expanded); for __OPTIMIZE__ the -E output differs between -O0 and -O2."""
import os, sys, json, random, subprocess, itertools, re, hashlib
from multiprocessing import Pool
W = '/home/mborland/Documents/cerastes/cerastes/.claude/worktrees/m4.6'
G = os.path.join(W, 'build/m4.6/s10/test-mutator-667b/gen3')
PIECES = ['0', '1', "'", '"', "'$'", "'\"'", '"\'"', '$', '\u00e9', '\\u00e9', '\\U000000e9', "'\u00e9'", "0'$'", "0'\u00e9'",
          "'x'", '"x"', 'R"(', ')"', 'R"x(', ')x"', 'u8"', "L'", 'a', '1e+', '.', "0x1'", "1'", "_", "'_'", '/*', '*/', '\\\n', "0'", "'9", '0$', '1$']
NATIVES = {'c': [('gcc-16', ['-std=c23']), ('clang-21', ['-std=c23'])],
           'cpp': [('g++-16', ['-std=c++20']), ('clang++-21', ['-std=c++20'])]}
def counter_src(a, b): return '#define DROP(x)\nint a = DROP(%s) __COUNTER__ DROP(%s);\nint f(void) { return 0; }\n' % (a, b)
def opt_src(a, b): return ('#define DROP(x)\n#if DROP(%s) __OPTIMIZE__ DROP(%s) + 0\n#define SEEN 1\n#else\n#define SEEN 0\n#endif\n'
                           'int f(void) { return SEEN; }\n') % (a, b)
def run_e(cc, flags, src, ext, O):
    p = os.path.join(G, 'tmp.%d.%s' % (os.getpid(), ext))
    open(p, 'w', encoding='utf-8').write(src)
    r = subprocess.run([cc, '-E', '-P', O] + flags + [p], capture_output=True, timeout=30)
    os.unlink(p)
    return r.returncode, r.stdout.decode('utf-8', 'replace')
def live(args):
    kind, lang, a, b = args
    ext = 'c' if lang == 'c' else 'cpp'
    res = {}
    for cc, fl in NATIVES[lang]:
        if kind == 'counter':
            rc, out = run_e(cc, fl, counter_src(a, b), ext, '-O0')
            res[cc] = rc == 0 and re.search(r'int a =\s*0\s*;', out) is not None
        else:
            rc0, o0 = run_e(cc, fl, opt_src(a, b), ext, '-O0')
            rc2, o2 = run_e(cc, fl, opt_src(a, b), ext, '-O2')
            res[cc] = rc0 == 0 and rc2 == 0 and o0 != o2
    return (kind, lang, a, b, res)
def shapes(n, seed):
    rnd = random.Random(seed)
    A = [p for p in PIECES] + [x + y for x in PIECES for y in PIECES]
    B = list(A) + ['']
    out = set()
    for a in PIECES:
        for b in PIECES + ['']:
            out.add((a, b))
    # audit shapes
    for a, b in [("0'$' '\"'", "'\"' '9'9"), ("0'$'", "'9'9"), ("0'\u00e9'", "'9'9"), ("0$'x' '\"'", "'\"' '9'9")]: out.add((a, b))
    while len(out) < n: out.add((rnd.choice(A), rnd.choice(B)))
    return sorted(out)
def hook(args):
    binp, kind, lang, a, b = args
    ext = 'c' if lang == 'c' else 'cpp'
    h = hashlib.md5(repr((kind, lang, a, b)).encode()).hexdigest()[:10]
    p = os.path.join(G, 'cases' + os.environ.get('GENTAG', ''), '%s_%s.%s' % (kind, h, ext))
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='utf-8').write(counter_src(a, b) if kind == 'counter' else opt_src(a, b))
    env = dict(os.environ)
    r = subprocess.run([binp, 'verify', p, '--std=' + ('c23' if lang == 'c' else 'c++20'), '--cerastes_verify_selftest=silicon_timeout'],
                       capture_output=True, timeout=120, env=env)
    out = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if 'Silicon did not finish within 0 seconds' in out: v = 'PASSED'
    else:
        m = re.search(r'error #(cerastes-\w+|\d+)', out)
        v = 'refused:' + (m.group(1) if m else 'other')
    return (kind, lang, a, b, v, p)
if __name__ == '__main__':
    os.makedirs(G, exist_ok=True)
    if sys.argv[1] == 'gen':
        n = int(sys.argv[2]); seed = int(sys.argv[3]) if len(sys.argv) > 3 else 1
        jobs = [(k, l, a, b) for (a, b) in shapes(n, seed) for k in ('counter', 'opt') for l in ('c', 'cpp')]
        with Pool(3) as pool: res = pool.map(live, jobs, chunksize=16)
        lv = [r for r in res if any(r[4].values())]
        json.dump(lv, open(os.path.join(G, 'shapes%s.json' % os.environ.get('GENTAG', '')), 'w'), ensure_ascii=False, indent=0)
        print(len(jobs), 'jobs;', len(lv), 'live in some native')
    else:
        binp = sys.argv[2]; tag = sys.argv[3]
        lv = json.load(open(os.path.join(G, 'shapes%s.json' % os.environ.get('GENTAG', ''))))
        with Pool(3) as pool: res = pool.map(hook, [(binp, k, l, a, b) for (k, l, a, b, _) in lv], chunksize=4)
        passed = [r for r in res if r[4] == 'PASSED']
        with open(os.path.join(G, 'result%s.%s.txt' % (os.environ.get('GENTAG', ''), tag)), 'w', encoding='utf-8') as f:
            for r in res: f.write('%s\t%s\t%r\t%r\t%s\n' % (r[4], r[0] + '/' + r[1], r[2], r[3], r[5]))
        print(len(res), 'live shapes;', len(passed), 'PASSED the gates (not refused)')
