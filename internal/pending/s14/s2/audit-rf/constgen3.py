#!/usr/bin/env python3
# constgen.py gen|check: random C constant expressions in a clause; a literal in the emitted wand must be the exact C value with no step out of range
import sys, json, random, pathlib, subprocess, re
A = pathlib.Path(__file__).parent; D = A / 'k3c'
T = {'char': (0, True, 8), 'signed char': (0, True, 8), 'unsigned char': (0, False, 8), 'short': (1, True, 16), 'unsigned short': (1, False, 16), 'int': (2, True, 32), 'unsigned': (2, False, 32), 'long': (3, True, 64), 'unsigned long': (3, False, 64), 'long long': (4, True, 64), 'unsigned long long': (4, False, 64)}
def rng(t): _, s, b = T[t]; return (-2**(b-1), 2**(b-1) - 1) if s else (0, 2**b - 1)
def prom(t): return 'int' if T[t][0] < 2 else t
def common(a, b):
    a, b = prom(a), prom(b)
    if a == b: return a
    (ra, sa, wa), (rb, sb, wb) = T[a], T[b]
    if sa == sb: return a if ra > rb else b
    u, s = (a, b) if not sa else (b, a)
    if T[u][0] >= T[s][0]: return u
    if T[s][2] > T[u][2]: return s
    return 'unsigned ' + s if s != 'int' else 'unsigned'
LIT = [('0', 'int', 0), ('1', 'int', 1), ('2', 'int', 2), ('3U', 'unsigned', 3), ('7L', 'long', 7), ('5UL', 'unsigned long', 5), ('9LL', 'long long', 9), ('4ULL', 'unsigned long long', 4), ("'a'", 'int', 97), ('RED', 'int', 1), ('BLUE', 'int', 3), ('INT_MAX', 'int', 2**31-1), ('INT_MIN', 'int', -2**31), ('UINT_MAX', 'unsigned', 2**32-1), ('LONG_MAX', 'long', 2**63-1), ('LONG_MIN', 'long', -2**63), ('ULONG_MAX', 'unsigned long', 2**64-1), ('sizeof(int)', 'unsigned long', 4), ('200', 'int', 200), ('70000', 'int', 70000), ('4294967296', 'long', 2**32), ('0x80000000', 'unsigned', 2**31)]
def exact(e):     # (type, value) or None when some step has no exact value
    k = e[0]
    if k == 'l': return e[2], e[3]
    if k == '?':
        c = exact(e[1]); a, b = exact(e[2]), exact(e[3])
        if c is None or a is None or b is None: return None
        t = common(a[0], b[0]); v = (a if c[1] else b)[1]
        return (t, v) if rng(t)[0] <= v <= rng(t)[1] else None
    a = exact(e[1] if k != 'cast' else e[2])
    if a is None: return None
    if k == 'cast': t, v = e[1], a[1]
    elif k in ('u-', 'u+', 'u~'): t = prom(a[0]); v = {'u-': -a[1], 'u+': a[1], 'u~': (-1 - a[1]) if T[t][1] else rng(t)[1] - a[1]}[k]
    else:
        b = exact(e[2])
        if b is None: return None
        if k in ('<<', '>>'):
            t = prom(a[0])
            if not 0 <= b[1] < T[t][2] or (k == '<<' and a[1] < 0): return None
            v = a[1] << b[1] if k == '<<' else a[1] >> b[1]
        else:
            t = common(a[0], b[0])
            for x in (a[1], b[1]):
                if not rng(t)[0] <= x <= rng(t)[1]: return None
            if k in '/%':
                if b[1] == 0: return None
                q = abs(a[1]) // abs(b[1]); q = q if (a[1] < 0) == (b[1] < 0) else -q
                v = q if k == '/' else a[1] - b[1] * q
            else: v = {'+': a[1] + b[1], '-': a[1] - b[1], '*': a[1] * b[1], '&': a[1] & b[1], '|': a[1] | b[1], '^': a[1] ^ b[1]}[k]
    return (t, v) if rng(t)[0] <= v <= rng(t)[1] else None
def c(e):
    k = e[0]
    if k == 'l': return e[1]
    if k == 'cast': return f'(({e[1]}){c(e[2])})'
    if k[0] == 'u': return f'({k[1]}{c(e[1])})'
    if k == '?': return f'({c(e[1])} ? {c(e[2])} : {c(e[3])})'
    return f'({c(e[1])} {k} {c(e[2])})'
def simple(e): return e[0] == 'l' or (e[0] in ('cast', 'u-', 'u+', '+', '-', '*') and all(simple(x) for x in e[1:] if isinstance(x, (list, tuple))))
def gen(R, d):
    r = R.random()
    if d == 0 or r < .15: return ('l',) + R.choice(LIT)
    if r < .40: return ('cast', R.choice(list(T)), gen(R, d - 1))
    if r < .55: return (R.choice(['u-', 'u-', 'u+', 'u~']), gen(R, d - 1))
    if r < .92: return (R.choice(['+', '-', '*']), gen(R, d - 1), gen(R, d - 1))
    if r < .98: return (R.choice(['/', '%', '<<', '>>', '&', '|', '^']), gen(R, d - 1), gen(R, d - 1))
    return ('?', gen(R, d - 1), gen(R, d - 1), gen(R, d - 1))
import os; NF, NE = int(os.environ.get("NF", 60)), 12
K = D
if sys.argv[1] == 'gen':
    src = (A / 'p/k1.c').read_text(); head = src[:src.index('int f(struct node *h)')]
    R = random.Random(int(os.environ.get("SEED", 20261225))); allx = []
    for f in range(NF):
        es = [gen(R, R.choice([1, 2, 2, 3])) for _ in range(NE)]; allx.append(es)
        cl = ' && '.join(f'(nodes_count(n) != {c(e)} || true)' for e in es)
        (D / f'k{f}.c').write_text(head + '''enum color { RED = 1, BLUE = 3 };
int f(struct node *h)
    CERASTES_REQUIRES(nodes(h))
    CERASTES_ENSURES(r, nodes(h))
{
  struct node *n = h;
  CERASTES_INVARIANT(nodes(n))
  CERASTES_DECREASES(nodes_count(n))
  CERASTES_KEEPS(true, %s)
  while (n != NULL) {
    CERASTES_UNFOLD(nodes(n));
    n = n->next;
  }
  return 0;
}
''' % cl)
    (D / 'exprs.json').write_text(json.dumps(allx))
    flat = [e for es in allx for e in es]; ok = [e for e in flat if exact(e) is not None]
    p = '#include <stdio.h>\n#include <limits.h>\nenum color { RED = 1, BLUE = 3 };\nstatic void p(__int128 v){ if (v < 0) printf("%lld\\n", (long long)v); else printf("%llu\\n", (unsigned long long)v); }\nint main(void){\n' + ''.join(f'p({c(e)});\n' for e in ok) + '}\n'
    (D / 'val.c').write_text(p); subprocess.run(['gcc', '-w', '-std=c2x', '-o', str(D / 'val'), str(D / 'val.c')], check=True)
    out = subprocess.run([str(D / 'val')], capture_output=True, text=True).stdout.split()
    print('expressions', len(flat), 'exact', len(ok), 'my evaluator against gcc: differ', sum(int(o) != exact(e)[1] for o, e in zip(out, ok)))
else:
    sys.argv = ['x', str(A / 'k3c' / 'none'), str(A)]
    exec((A / 'check.py').read_text().split('\nR = random.Random(7)')[0], NS := {}); wands, parse = NS['wands'], NS['parse']
    st = dict(literal=0, ghost=0, other=0, wrong=0, exact_simple_not_folded=0, no_vpr=0)
    for f, es in enumerate(json.loads((K / 'exprs.json').read_text())):
        vp = K / 'v' / f'k{f}.vpr'
        if not vp.exists(): st['no_vpr'] += 1; print(f, 'no vpr'); continue
        l = [l for l in vp.read_text().split('\n') if l.strip().startswith('package')][0]
        t = parse(re.sub(r'\s*\{\s*$', '', l.strip()[8:])); found = []
        def walk(e):
            if not isinstance(e, tuple): return
            if e[0] == '!=' and e[1][0] == 'oldlhs': found.append(e[2]); return
            for x in e[1:]: walk(x)
        side = t[2]; walk(side[2] if side[0] == '&&' else side)
        if len(found) > len(es): found = found[-len(es):]
        if len(found) != len(es): st['other'] += 1; print(f, 'terms', len(found)); continue
        for e, b in zip(es, found):
            ev_ = exact(e)
            v = b[1] if b[0] == 'c' else (-b[1][1] if b[0] == 'neg' and b[1][0] == 'c' else None)
            if v is None:
                if b[0] == 'id': st['ghost'] += 1
                else: st['other'] += 1; print(f, 'other term', b)
                if ev_ is not None and simple(e):
                    st['exact_simple_not_folded'] += 1
                    if st['exact_simple_not_folded'] < 6: print('not folded:', c(e))
            else:
                st['literal'] += 1
                if ev_ is None or ev_[1] != v: st['wrong'] += 1; print('WRONG', c(e), 'emitted', v, 'exact', ev_)
    print(st)
