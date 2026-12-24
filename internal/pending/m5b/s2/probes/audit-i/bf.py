#!/usr/bin/env python3
# brute force: python model (EDG typing: int32 for char/bool, intmax, uintmax) vs EDG diagnostics, one file per mode
import sys, os, random, subprocess, re, tempfile
A = '/tmp/claude-1000/s/459125290560/scratchpad/audit-i'
F = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-i'
seed = int(sys.argv[1]); N = int(sys.argv[2]); lang = sys.argv[3]; maxd = int(sys.argv[4]) if len(sys.argv) > 4 else 3
R = random.Random(seed)
I, M, U = 'i', 'm', 'u'   # int32 signed, intmax, uintmax
RNG = {I: (-2**31, 2**31 - 1), M: (-2**63, 2**63 - 1), U: (0, 2**64 - 1)}
W = {I: 32, M: 64, U: 64}
def wrap(v, t):
    lo, hi = RNG[t]; n = 1 << W[t]
    v %= n
    if t != U and v > hi: v -= n
    return v
LITS = [('0', M, 0), ('1', M, 1), ('2', M, 2), ('3', M, 3), ('31', M, 31), ('32', M, 32), ('33', M, 33), ('62', M, 62), ('63', M, 63), ('64', M, 64), ('65', M, 65),
        ('9223372036854775807', M, 2**63 - 1), ('0x7FFFFFFFFFFFFFFF', M, 2**63 - 1), ('0x8000000000000000', U, 2**63),
        ('18446744073709551615u', U, 2**64 - 1), ('0xFFFFFFFFFFFFFFFF', U, 2**64 - 1), ('0u', U, 0), ('1u', U, 1), ('2U', U, 2), ('63u', U, 63), ('64u', U, 64),
        ('2147483647', M, 2**31 - 1), ('2147483648', M, 2**31), ('4294967295', M, 2**32 - 1), ('0xFFFFFFFF', M, 2**32 - 1), ('4294967296', M, 2**32),
        ('1L', M, 1), ('1ul', U, 1), ('1LL', M, 1), ('0x7fffffffffffffffULL', U, 2**63 - 1), ('9223372036854775808u', U, 2**63), ('4611686018427387904', M, 2**62),
        ("'a'", I, 97), ("'\\0'", I, 0), ("'\\1'", I, 1), ("'\\xff'", I, -1), ("'\\x7f'", I, 127), ("'\\x80'", I, -128), ("'\\37'", I, 31), ("' '", I, 32), ("'?'", I, 63), ("'@'", I, 64), ("L'a'", I, 97),
        ('true', 'b', 1), ('false', 'b', 0)]
BIN = ['*', '/', '%', '+', '-', '<<', '>>', '<', '>', '<=', '>=', '==', '!=', '&', '^', '|', '&&', '||']
UN = ['-', '~', '!', '+']
class Ev(Exception): pass
def gen(d):
    r = R.random()
    if d == 0 or r < 0.25:
        return ('lit', R.choice(LITS))
    if r < 0.45: return ('un', R.choice(UN), gen(d - 1))
    if r < 0.9: return ('bin', R.choice(BIN), gen(d - 1), gen(d - 1))
    return ('q', gen(d - 1), gen(d - 1), gen(d - 1))
def s(e):
    if e[0] == 'lit': return e[1][0]
    if e[0] == 'un': return '(%s %s)' % (e[1], s(e[2]))
    if e[0] == 'bin': return '(%s %s %s)' % (s(e[2]), e[1], s(e[3]))
    return '(%s ? %s : %s)' % (s(e[1]), s(e[2]), s(e[3]))
def booltype(): return I if lang == 'cpp' else M
def uac(a, b):
    if U in (a, b): return U
    if M in (a, b): return M
    return I
def conv(v, f, t, st, ev):
    if ev and not (RNG[t][0] <= v <= RNG[t][1]): st['ev'].append('conv')
    return wrap(v, t)
def e_(e, st, ev=True):
    k = e[0]
    if k == 'lit':
        t = e[1][1]
        if t == 'b': t = I   # bool -> int (C++), C23: assumed the same
        return e[1][2], t
    if k == 'un':
        v, t = e_(e[2], st, ev); op = e[1]
        if op == '!': return int(v == 0), booltype()
        if op == '+': return v, t
        if op == '~': return wrap(~v, t) if t != U else (2**64 - 1 - v), t
        r = -v
        if ev and not (RNG[t][0] <= r <= RNG[t][1]): st['ev'].append('neg')
        return wrap(r, t), t
    if k == 'q':
        c, _ = e_(e[1], st, ev)
        a, ta = e_(e[2], st, ev and c != 0); b, tb = e_(e[3], st, ev and c == 0)
        t = uac(ta, tb)
        if c != 0: return conv(a, ta, t, st, ev), t
        return conv(b, tb, t, st, ev), t
    op = e[1]
    if op in ('&&', '||'):
        a, ta = e_(e[2], st, ev)
        sc = (a == 0) if op == '&&' else (a != 0)
        b, tb = e_(e[3], st, ev and not sc)
        if op == '&&': return int(a != 0 and b != 0), booltype()
        return int(a != 0 or b != 0), booltype()
    a, ta = e_(e[2], st, ev); b, tb = e_(e[3], st, ev)
    if op in ('<<', '>>'):
        t = ta
        if b < 0:
            if ev: st['ev'].append('negcount')
            return 0, t
        if b >= W[t]:
            if ev: st['ev'].append('count')
            return 0, t
        if op == '>>': return a >> b, t
        if a < 0:
            if ev: st['ev'].append('shlneg')
            return wrap(a << b, t), t
        r = a << b
        if ev and not (RNG[t][0] <= r <= RNG[t][1]): st['ev'].append('shl')
        return wrap(r, t), t
    t = uac(ta, tb)
    a = conv(a, ta, t, st, ev); b = conv(b, tb, t, st, ev)
    if op in ('<', '>', '<=', '>=', '==', '!='):
        r = {'<': a < b, '>': a > b, '<=': a <= b, '>=': a >= b, '==': a == b, '!=': a != b}[op]
        return int(r), booltype()
    if op in ('/', '%'):
        if b == 0:
            if ev: st['ev'].append('div0')
            return 0, t
        q = abs(a) // abs(b)
        if (a < 0) != (b < 0): q = -q
        if ev and not (RNG[t][0] <= q <= RNG[t][1]): st['ev'].append('divovf')
        if op == '/': return wrap(q, t), t
        return wrap(a - q * b, t) if RNG[t][0] <= q <= RNG[t][1] else 0, t
    r = {'+': a + b, '-': a - b, '*': a * b, '&': a & b, '^': a ^ b, '|': a | b}[op]
    if ev and not (RNG[t][0] <= r <= RNG[t][1]): st['ev'].append('arith')
    return wrap(r, t), t
tests = []
while len(tests) < N:
    e = gen(R.randint(1, maxd)); st = {'ev': []}
    v, t = e_(e, st)
    tests.append((s(e), st['ev'], v != 0))
src = ''.join('#if %s\n#warning RES_T\n#else\n#warning RES_F\n#endif\n' % t[0] for t in tests)
env = dict(os.environ, EDG_BASE=F + '/bases/docker/dev-env/gcc')
with tempfile.TemporaryDirectory() as td:
    fn = os.path.join(td, 't.c' if lang == 'c' else 't.cpp'); open(fn, 'w').write(src)
    cmd = [A + '/bin/cpfe', '--c23' if lang == 'c' else '--c++20', '--no_code_gen', '--no_wrap_diagnostics', '--display_error_number', '--clang_version=210108',
           '--error_limit=1000000', '--diag_suppress=61,62,63,39,179,68,69,188,546,940,1305,2803', '--diag_error=pp_value_wraps', fn]
    p = subprocess.run(cmd, capture_output=True, text=True, cwd=td, env=env, timeout=600)
out = p.stdout + p.stderr
errs = {}; truth = {}
for m in re.finditer(r'line (\d+): (error|warning|remark|catastrophic error) #(\d+)(?:-D)?: (.*)', out):
    ln = int(m.group(1)); k = (ln - 1) // 5; off = (ln - 1) % 5
    if m.group(3) == '1105': truth[k] = 'T' in m.group(4).split('RES_')[1][:1] if 'RES_' in m.group(4) else None
    elif m.group(2) != 'warning' and m.group(2) != 'remark': errs.setdefault(k, []).append(m.group(3))
miss = over = wrongt = 0; n_ev = 0
for k, (txt, ev, tv) in enumerate(tests):
    e = errs.get(k, [])
    if ev:
        n_ev += 1
        if not e: miss += 1; print('MISS  %s  model=%s edg_truth=%s' % (txt, ev, truth.get(k)))
    else:
        if e: over += 1; print('OVER  %s  edg=%s' % (txt, e))
        elif truth.get(k) != tv: wrongt += 1; print('TRUTH %s  model=%s edg=%s' % (txt, tv, truth.get(k)))
if os.environ.get("SAMPLE"):
    import collections
    c = collections.Counter(); c2 = collections.Counter()
    for k, (txt, ev, tv) in enumerate(tests):
        if ev: c[ev[0] + ":" + ",".join(sorted(set(errs.get(k, []))))] += 1
        else: c2[str(truth.get(k))] += 1
    print(sorted(c.items())); print(c2)
    for k in range(0, 40):
        print(tests[k], errs.get(k), truth.get(k))
print('seed %d lang %s: %d tests, %d with events, MISS %d, OVER %d, TRUTH %d; rc=%d' % (seed, lang, N, n_ev, miss, over, wrongt, p.returncode))
