#!/usr/bin/env python3
"""directive-level matrix: each case is a text that declares `int M_k = <value>;` (or R_k for several) -- the values of the three
front ends compared, then each difference run through frozen/base's no-Silicon hook.  One process at a time."""
import os, re, subprocess, sys, tempfile
import oracle
env = oracle.env
W = oracle.W
BASE = W + '/build/m4.6/s11/frozen/base/cerastes'
D = os.path.abspath('dm')

def run(cmd, **kw):
    return subprocess.run(cmd, capture_output=True, timeout=60, cwd=D, **kw)

def edg(p, cpp):
    inc = env['EDG_CLANG_INCL_SCRAPE' if cpp else 'EDG_CLANG_CINCL_SCRAPE'].split(':')
    out = D + '/o.int.c'
    if os.path.exists(out): os.unlink(out)
    r = run([env['CPFE'], '--clang_version=' + env['EDG_CLANG_VER_SCRAPE']] + ['--sys_include=' + d for d in inc] +
            ['--c++20' if cpp else '--c23', '--gen_c_file_name=' + out, p], env=dict(os.environ, EDG_BASE=env['EDG_BASE']))
    msg = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if r.returncode != 0 or not os.path.exists(out): return None, msg
    t = open(out, encoding='latin-1').read()
    return tuple(re.findall(r'\bint ([MR]_\w+) = ([^;]*);', t)), msg

def native(cc, p, cpp):
    r = run([cc, '-std=c++20' if cpp else '-std=c23', '-S', '-o', '-', '-O0', p])
    msg = r.stderr.decode('utf-8', 'replace')
    if r.returncode != 0: return None, msg
    out = r.stdout.decode('latin-1')
    res = []
    for m in re.finditer(r'^([MR]_\w+):\n\s*\.(long|zero)\s+(-?\d+)', out, re.M):
        res.append((m.group(1), '0' if m.group(2) == 'zero' else str(int(m.group(3)))))
    return tuple(res), msg

def norm(t):
    if t is None: return None
    out = {}
    for n, v in t:
        v = v.strip().strip('()')
        out[n] = v
    return out

def hook(p, cpp):
    q = D + '/hook.' + ('cpp' if cpp else 'c')
    t = open(p, 'rb').read()
    t = re.sub(rb'(?m)^int ([MR]_\w+) = ([^;\n]*);', rb'enum { \1 = \2 };', t)
    open(q, 'wb').write(t + b'\nint cerastes_probe(void) { return 0; }\n')
    p = q
    r = run([BASE, 'verify', p, '--std=' + ('c++20' if cpp else 'c23'), '--cerastes_verify_selftest=silicon_timeout'])
    out = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if 'Silicon did not finish within 0 seconds' in out: return 'REACHES-VIPER', out
    m = [l for l in out.split('\n') if 'error' in l]
    return 'refused: ' + (m[0][-90:] if m else out[:90]), out

def case(name, text, langs=('c', 'cpp'), files=None, verbose=False):
    for fn, c in (files or {}).items():
        os.makedirs(os.path.dirname(os.path.join(D, fn)) or D, exist_ok=True)
        open(os.path.join(D, fn), 'w').write(c)
    for l in langs:
        cpp = l == 'cpp'
        p = '%s/%s.%s' % (D, name, l)
        open(p, 'w', encoding='utf-8').write(text)
        e, em = edg(p, cpp)
        if e is None:
            if verbose: print(name, l, 'edg rejects:', em[:300])
            continue
        g, gm = native(env['CERASTES_GCC_CXX' if cpp else 'CERASTES_GCC_CC'], p, cpp)
        c, cm = native(env['CERASTES_CLANG_CXX' if cpp else 'CERASTES_CLANG_CC'], p, cpp)
        e, g, c = norm(e), norm(g), norm(c)
        if verbose: print(name, l, 'edg', e, 'gcc', g, 'clang', c)
        diff = []
        for nm, x in (('gcc', g), ('clang', c)):
            if x is not None and x != e: diff.append((nm, {k: (e.get(k), x.get(k)) for k in set(e) | set(x) if e.get(k) != x.get(k)}))
        if diff:
            h, out = hook(p, cpp)
            warn = 'silent' if not em.strip() else 'edg warns'
            nat = []
            for nm, m in (('gcc', gm), ('clang', cm)):
                if any(nm == d[0] for d in diff): nat.append(nm + (' silent' if not m.strip() else ' warns'))
            print('DIFF %-22s %-3s %s | %s | %s %s' % (name, l, diff, h, warn, nat))
