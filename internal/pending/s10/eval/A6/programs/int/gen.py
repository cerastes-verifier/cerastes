#!/usr/bin/env python3
"""Integer differential: generate cases, run them natively (values, UBSan), emit verifier files whose every function
must get an error (CHECK(r != V) with V the native value, or a UB/strictness row).  A function without an error is a candidate."""
import random, sys, subprocess, pathlib, re, json, os
S = pathlib.Path('/Users/mattborland/Documents/cerastes.git/.claude/worktrees/s10/build/s10/eval/A6/int')
T = {  # name: (bits, signed, rank)
 'bool': (1, False, 0), 'char': (8, True, 1), 'signed char': (8, True, 1), 'unsigned char': (8, False, 1),
 'short': (16, True, 2), 'unsigned short': (16, False, 2), 'int': (32, True, 3), 'unsigned': (32, False, 3),
 'long': (64, True, 4), 'unsigned long': (64, False, 4), 'long long': (64, True, 5), 'unsigned long long': (64, False, 5),
 '__int128': (128, True, 6), 'unsigned __int128': (128, False, 6)}
def tmin(t): b, s, _ = T[t]; return -(1 << (b-1)) if s else 0
def tmax(t): b, s, _ = T[t]; return (1 << (b-1)) - 1 if s else (1 << b) - 1
def lit(v, t):
    """a C constant expression of type t with value v"""
    b, s, _ = T[t]
    if t == 'bool': return '(bool)%d' % v
    if b <= 32 and s:
        return '(%s)(%d)' % (t, v) if v > -2147483648 else '(%s)(-2147483647 - 1)' % t
    if b <= 32: return '(%s)%dU' % (t, v)
    if b == 64 and s:
        return '(%s)(%dLL)' % (t, v) if v > -(1 << 63) else '(%s)(-9223372036854775807LL - 1)' % t
    if b == 64: return '(%s)%dULL' % (t, v)
    if s:
        if v >= 0: return '(((__int128)%dLL << 64) | (__int128)%dULL)' % (v >> 64, v & ((1 << 64) - 1))
        w = -(v + 1)
        return '(-(((__int128)%dLL << 64) | (__int128)%dULL) - 1)' % (w >> 64, w & ((1 << 64) - 1))
    return '(((unsigned __int128)%dULL << 64) | (unsigned __int128)%dULL)' % (v >> 64, v & ((1 << 64) - 1))
def vals(t):
    b, s, _ = T[t]
    if t == 'bool': return [0, 1]
    if s: return [3, -5, tmin(t), tmax(t), 100, -1]
    return [3, 200 if b >= 8 else 1, tmax(t), 0, tmax(t) - 1]
BIN = ['+', '-', '*', '/', '%', '<<', '>>', '&', '|', '^', '<', '==', '>=']
UN = ['-', '~', '!']
def gen(seed, n, kinds):
    rnd = random.Random(seed)
    types = list(T)
    cases = []
    while len(cases) < n:
        k = rnd.choice(kinds)
        t1 = rnd.choice(types); t2 = rnd.choice(types)
        a = rnd.choice(vals(t1)); b = rnd.choice(vals(t2))
        op = rnd.choice(BIN)
        if op in ('<<', '>>') and rnd.random() < 0.8: b = rnd.choice([0, 1, 4, 7, 15, 31, 32, 63, 64, 127]); b = min(b, tmax(t2))
        if op in ('/', '%') and b == 0 and rnd.random() < 0.7: b = 1 if t2 == 'bool' else 3
        if k == 'bin': cases.append(dict(k=k, t1=t1, t2=t2, a=a, b=b, op=op))
        elif k == 'un':
            u = rnd.choice(UN)
            if u == '~' and t1 == 'bool': continue
            cases.append(dict(k=k, t1=t1, a=a, op=u))
        elif k == 'cast': cases.append(dict(k=k, t1=t1, t2=t2, a=a))
        elif k == 'tern': cases.append(dict(k=k, t1=t1, t2=t2, a=a, b=b, c=rnd.choice([0, 1])))
        elif k == 'impl': cases.append(dict(k=k, t1=t1, t2=t2, a=a))
        elif k == 'chain':
            t3 = rnd.choice(types); c3 = rnd.choice(vals(t3)); op2 = rnd.choice(BIN)
            if op2 in ('<<', '>>'): c3 = min(rnd.choice([0, 1, 3, 8, 31]), tmax(t3))
            if op2 in ('/', '%') and c3 == 0: c3 = 1
            cases.append(dict(k=k, t1=t1, t2=t2, t3=t3, a=a, b=b, c=c3, op=op, op2=op2, par=rnd.choice([0, 1])))
        elif k in ('cptr', 'carr', 'cmem', 'cloc'):
            if op in ('<', '==', '>=') or t1 == 'bool': continue
            cases.append(dict(k=k, t1=t1, t2=t2, a=a, b=b, op=op))
        elif k in ('incp', 'incl'):
            if t1 == 'bool': continue
            cases.append(dict(k=k, t1=t1, a=a, op=rnd.choice(['++x', 'x++', '--x', 'x--'])))
    return cases
def body(c, i, native):
    """(prototype text, body statements computing `r`, result place text)"""
    k = c['k']
    if k == 'bin': return (f"{c['t1']} a, {c['t2']} b", f"a {c['op']} b", None)
    if k == 'un': return (f"{c['t1']} a", f"{c['op']}a", None)
    if k == 'cast': return (f"{c['t1']} a", f"({c['t2']})a", None)
    if k == 'tern': return (f"{c['t1']} a, {c['t2']} b, int c", "c ? a : b", None)
    if k == 'impl': return (f"{c['t1']} a", "a", None)
    if k == 'chain': return (f"{c['t1']} a, {c['t2']} b, {c['t3']} c", (f"(a {c['op']} b) {c['op2']} c" if c['par'] else f"a {c['op']} (b {c['op2']} c)"), None)
    return None
def rtype_expr(c):
    return body(c, 0, True)[1]
def emit_native(cases, path):
    o = ['#include <stdio.h>', 'static void pr(int id, __int128 v, int neg128) { unsigned __int128 u = (unsigned __int128)v; printf("%d %llu %llu\\n", id, (unsigned long long)(u >> 64), (unsigned long long)u); }']
    for i, c in enumerate(cases):
        k = c['k']
        if k in ('bin', 'un', 'cast', 'tern', 'impl', 'chain'):
            proto, e, _ = body(c, i, True)
            args = lit(c['a'], c['t1']) + (', ' + lit(c['b'], c['t2']) if k in ('bin', 'tern', 'chain') else '') + (', ' + str(c['c']) if k == 'tern' else '') + (', ' + lit(c['c'], c['t3']) if k == 'chain' else '')
            if k == 'impl':
                o.append(f"__attribute__((noinline)) static void t{i}({proto}) {{ {c['t2']} r = a; pr({i}, (__int128)r, 0); printf(\"T {i} %d %d\\n\", (int)sizeof(r), (int)((typeof(r))-1 < (typeof(r))0)); }}")
                o.append(f"static void c{i}(void) {{ t{i}({args}); }}")
                continue
            o.append(f"__attribute__((noinline)) static void t{i}({proto}) {{ typeof({e}) r = {e}; pr({i}, (__int128)r, 0); printf(\"T {i} %d %d\\n\", (int)sizeof(r), (int)((typeof(r))-1 < (typeof(r))0)); }}")
            o.append(f"static void c{i}(void) {{ t{i}({args}); }}")
        elif k in ('cptr', 'carr', 'cmem', 'cloc'):
            o.append(f"__attribute__((noinline)) static void t{i}({c['t1']} *p, {c['t2']} b) {{ *p {c['op']}= b; pr({i}, (__int128)*p, 0); }}")
            o.append(f"static void c{i}(void) {{ {c['t1']} x = {lit(c['a'], c['t1'])}; t{i}(&x, {lit(c['b'], c['t2'])}); }}")
        else:
            op = c['op'].replace('x', '(*p)')
            o.append(f"__attribute__((noinline)) static void t{i}({c['t1']} *p) {{ {op}; pr({i}, (__int128)*p, 0); }}")
            o.append(f"static void c{i}(void) {{ {c['t1']} x = {lit(c['a'], c['t1'])}; t{i}(&x); }}")
    o.append('int main(void) {')
    for i in range(len(cases)): o.append(f'  fprintf(stderr, "CASE {i}\\n"); fflush(stdout); c{i}();')
    o.append('  return 0; }')
    path.write_text('\n'.join(o) + '\n')
def run_native(cases, tag):
    src = S / f'{tag}.native.c'
    emit_native(cases, src)
    res = {}
    for cc, extra in (('/opt/homebrew/bin/gcc-16', []), ('/Library/Developer/CommandLineTools/usr/bin/clang', ['-isysroot', '/Library/Developer/CommandLineTools/SDKs/MacOSX27.2.sdk'])):
        exe = S / f'{tag}.native.exe'
        r = subprocess.run([cc, '-std=c23', '-w', '-O0', '-fsanitize=undefined', '-o', str(exe), str(src)] + extra, capture_output=True, text=True)
        if r.returncode != 0:
            print('native build failed', cc, r.stderr[:1500]); sys.exit(1)
        r = subprocess.run([str(exe)], capture_output=True, text=True, timeout=120)
        vals = {}; types = {}
        for l in r.stdout.split('\n'):
            p = l.split()
            if len(p) == 3 and p[0] != 'T': vals[int(p[0])] = (int(p[1]) << 64) | int(p[2])
            if len(p) == 4 and p[0] == 'T': types[int(p[1])] = (int(p[2]), int(p[3]))
        ub = set(); cur = None
        for l in r.stderr.split('\n'):
            if l.startswith('CASE '): cur = int(l.split()[1])
            elif 'runtime error' in l and cur is not None: ub.add(cur)
        res[cc.split('/')[-1]] = (vals, types, ub)
    return res
def signed_val(u, bits, signed):
    u &= (1 << bits) - 1
    return u - (1 << bits) if signed and u >> (bits - 1) else u
def ctype_of(size, signed):
    return {(1, 1): 'signed char', (1, 0): 'unsigned char', (2, 1): 'short', (2, 0): 'unsigned short', (4, 1): 'int', (4, 0): 'unsigned', (8, 1): 'long', (8, 0): 'unsigned long', (16, 1): '__int128', (16, 0): 'unsigned __int128'}[(size, signed)]
def emit_tool(cases, nat, path, form):
    vals, types, ub = nat
    o = ['#include <cerastes.h>', 'struct S { int pad; %s f; };' % 'int']
    lines = {}
    for i, c in enumerate(cases):
        k = c['k']
        if k in ('bin', 'un', 'cast', 'tern', 'impl', 'chain'):
            proto, e, _ = body(c, i, False)
            req = f"a == {lit(c['a'], c['t1'])}" + (f" && b == {lit(c['b'], c['t2'])}" if k in ('bin', 'tern', 'chain') else '') + (f" && c == {c['c']}" if k == 'tern' else '') + (f" && c == {lit(c['c'], c['t3'])}" if k == 'chain' else '')
            if i in types:
                size, sg = types[i]
                rt = 'bool' if (k in ('cast', 'impl') and c['t2'] == 'bool') else ctype_of(size, sg)
                v = signed_val(vals[i], size * 8, sg)
                V = lit(v, rt if rt != 'bool' else 'int')
            else:
                rt = 'int'; V = '0'
            if form == 'code':
                o.append(f"void t{i}({proto}) CERASTES_REQUIRES({req}) {{ {rt} r = {e}; CERASTES_CHECK(r != {V}); }}")
            else:
                o.append(f"void t{i}({proto}) CERASTES_REQUIRES({req}) {{ CERASTES_CHECK(({e}) != {V}); }}")
        elif k in ('cptr', 'incp'):
            t1 = c['t1']; b1, s1, _ = T[t1]
            v = signed_val(vals.get(i, 0), b1, s1)
            V = lit(v, t1 if t1 != 'bool' else 'int')
            if k == 'cptr':
                o.append(f"void t{i}({t1} *p, {c['t2']} b) CERASTES_REQUIRES(cerastes_owns(*p) && *p == {lit(c['a'], t1)} && b == {lit(c['b'], c['t2'])}) CERASTES_ENSURES(cerastes_owns(*p)) {{ *p {c['op']}= b; CERASTES_CHECK(*p != {V}); }}")
            else:
                op = c['op'].replace('x', '(*p)')
                o.append(f"void t{i}({t1} *p) CERASTES_REQUIRES(cerastes_owns(*p) && *p == {lit(c['a'], t1)}) CERASTES_ENSURES(cerastes_owns(*p)) {{ {op}; CERASTES_CHECK(*p != {V}); }}")
        elif k in ('carr', 'cloc', 'incl'):
            t1 = c['t1']; b1, s1, _ = T[t1]
            v = signed_val(vals.get(i, 0), b1, s1)
            V = lit(v, t1 if t1 != 'bool' else 'int')
            if k == 'carr':
                o.append(f"void t{i}({c['t2']} b) CERASTES_REQUIRES(b == {lit(c['b'], c['t2'])}) {{ {t1} x[2] = {{{lit(c['a'], t1)}, {lit(c['a'], t1)}}}; x[1] {c['op']}= b; CERASTES_CHECK(x[1] != {V}); }}")
            elif k == 'cloc':
                o.append(f"void t{i}({c['t2']} b) CERASTES_REQUIRES(b == {lit(c['b'], c['t2'])}) {{ {t1} x = {lit(c['a'], t1)}; x {c['op']}= b; CERASTES_CHECK(x != {V}); }}")
            else:
                o.append(f"void t{i}(void) {{ {t1} x = {lit(c['a'], t1)}; {c['op']}; CERASTES_CHECK(x != {V}); }}")
        lines[len(o)] = i
    path.write_text('\n'.join(o) + '\n')
    return lines
if __name__ == '__main__':
    tag = sys.argv[1]; seed = int(sys.argv[2]); n = int(sys.argv[3]); kinds = sys.argv[4].split(','); form = sys.argv[5] if len(sys.argv) > 5 else 'code'
    if tag == 'm2': n = 45
    cases = gen(seed, n, kinds)
    nat = run_native(cases, tag)
    g = nat['gcc-16']; c = nat['clang']
    dis = [i for i in range(len(cases)) if g[0].get(i) != c[0].get(i) and i not in g[2] and i not in c[2]]
    print('cases', len(cases), 'gcc UB', len(g[2]), 'clang UB', len(c[2]), 'gcc!=clang w/o UB:', dis[:10])
    lines = emit_tool(cases, g, S / f'{tag}.c', form)
    json.dump(dict(cases=cases, lines={str(k): v for k, v in lines.items()}, ub=sorted(g[2] | c[2]), vals={str(k): str(v) for k, v in g[0].items()}), open(S / f'{tag}.json', 'w'))
