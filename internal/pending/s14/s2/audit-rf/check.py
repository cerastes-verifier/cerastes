#!/usr/bin/env python3
# check.py DIR VPRDIR: each emitted side of each wand against an independent C evaluation of the clause (value and definedness), and the give-back's row against the wand's left side
import sys, re, json, pathlib, random
D, V = map(pathlib.Path, sys.argv[1:3])
MIN, MAX = -2**31, 2**31 - 1
class UB(Exception): pass
class Undef(Exception): pass
def tdiv(a, b): q = abs(a) // abs(b); return q if (a < 0) == (b < 0) else -q
def rng(v, lo=MIN, hi=MAX):
    if not lo <= v <= hi: raise UB
    return v
def ref(e, env):
    k = e[0]
    if k == 'g': return env['A']
    if k == 'w': return env['B']
    if k == 'v': return env[e[1]]
    if k == 'c': return e[1]
    if k == 't': return True
    if k == 'f': return False
    if k == '&&': return bool(ref(e[1], env)) and bool(ref(e[2], env))
    if k == '||': return bool(ref(e[1], env)) or bool(ref(e[2], env))
    if k == '!': return not ref(e[1], env)
    if k == '?': return ref(e[2], env) if ref(e[1], env) else ref(e[3], env)
    a = ref(e[1], env)
    if k == 'neg': return rng(-a)
    if k == 'short': return rng(a, -32768, 32767)
    b = ref(e[2], env)
    if k == '+': return rng(a + b)
    if k == '-': return rng(a - b)
    if k == '*': return rng(a * b)
    if k in '/%':
        if b == 0 or (a == MIN and b == -1): raise UB
        return tdiv(a, b) if k == '/' else a - b * tdiv(a, b)
    if k == '<<':
        if not 0 <= b < 32 or a < 0: raise UB
        return rng(a << b)
    if k == '>>':
        if not 0 <= b < 32: raise UB
        return a >> b
    return {'<': a < b, '<=': a <= b, '>': a > b, '>=': a >= b, '==': a == b, '!=': a != b}[k]
TOK = re.compile(r'\s*(--\*|==>|<==>|\|\||&&|==|!=|<=|>=|:=|[-+*\\/%<>!?:(),\[\]]|\d+|\w+)')
def toks(s):
    out, p = [], 0
    s = s.rstrip()
    while p < len(s):
        m = TOK.match(s, p)
        if not m: raise SyntaxError(s[p:p+40])
        out.append(m.group(1)); p = m.end()
    return out
class P:
    def __init__(s, t): s.t, s.i = t, 0
    def pk(s): return s.t[s.i] if s.i < len(s.t) else None
    def nx(s): s.i += 1; return s.t[s.i - 1]
    def ex(s, x):
        y = s.nx()
        if y != x: raise SyntaxError(f'{x} expected, {y}')
    def expr(s):
        c = s.imp()
        if s.pk() == '?':
            s.nx(); a = s.expr(); s.ex(':'); b = s.expr(); return ('?', c, a, b)
        return c
    def imp(s):
        a = s.wand()
        if s.pk() == '==>': s.nx(); return ('==>', a, s.imp())
        return a
    def wand(s):
        a = s.lv(0)
        if s.pk() == '--*': s.nx(); return ('--*', a, s.wand())
        return a
    L = [['||'], ['&&'], ['==', '!='], ['<', '<=', '>', '>='], ['+', '-'], ['*', '\\', '%']]
    def lv(s, k):
        if k == len(s.L): return s.un()
        a = s.lv(k + 1)
        while s.pk() in s.L[k]: o = s.nx(); a = (o, a, s.lv(k + 1))
        return a
    def un(s):
        if s.pk() == '!': s.nx(); return ('!', s.un())
        if s.pk() == '-': s.nx(); return ('neg', s.un())
        return s.at()
    def at(s):
        x = s.nx()
        if x == '(': e = s.expr(); s.ex(')'); return e
        if x.isdigit(): return ('c', int(x))
        if x == 'old': s.ex('['); s.ex('lhs'); s.ex(']'); s.ex('('); e = s.expr(); s.ex(')'); return ('oldlhs', e)
        if s.pk() == '(':
            s.nx(); a = []
            while s.pk() != ')':
                a.append(s.expr())
                if s.pk() == ',': s.nx()
            s.nx(); return ('fn', x, *a)
        return ('id', x)
def parse(s):
    p = P(toks(s)); e = p.expr()
    if p.pk() is not None: raise SyntaxError('rest ' + p.pk())
    return e
def ev(e, env, side):
    k = e[0]
    if k == 'c': return e[1]
    if k == 'id':
        if e[1] in ('true', 'false'): return e[1] == 'true'
        return env[e[1]]
    if k == 'oldlhs':
        if side != 'R' or e[1][0] != 'fn' or e[1][2] != ('id', '@A'): raise SyntaxError('old over ' + str(e))
        return env['A']
    if k == 'fn':
        n = e[1]
        if n.startswith('pgw_nodes_count') or n.startswith('pg_nodes_count'):
            who = e[2][1]
            if who == '@A':
                if side == 'R': raise SyntaxError('pgw(a) on the right without old[lhs]')
                return env['A']
            if who == '@B' and side == 'R': return env['B']
            raise SyntaxError(str(e))
        a = [ev(x, env, side) for x in e[2:]]
        if n in ('c_div', 'c_rem'):
            if a[1] == 0: raise Undef
            return tdiv(*a) if n == 'c_div' else a[0] - a[1] * tdiv(*a)
        if n == 'c_pow2':
            if a[0] < 0: raise Undef
            return 2 ** min(a[0], 200)
        if n == 'c_shr':
            if not 0 <= a[1]: raise Undef
            return a[0] >> min(a[1], 200)
        raise SyntaxError(n)
    if k == '!': return not ev(e[1], env, side)
    if k == 'neg': return -ev(e[1], env, side)
    if k == '&&': return ev(e[1], env, side) and ev(e[2], env, side)
    if k == '||': return ev(e[1], env, side) or ev(e[2], env, side)
    if k == '==>': return (not ev(e[1], env, side)) or ev(e[2], env, side)
    if k == '?': return ev(e[2], env, side) if ev(e[1], env, side) else ev(e[3], env, side)
    a, b = ev(e[1], env, side), ev(e[2], env, side)
    if k == '+': return a + b
    if k == '-': return a - b
    if k == '*': return a * b
    if k == '\\':
        if b == 0: raise Undef
        return a // b
    if k == '%':
        if b == 0: raise Undef
        return a % b
    return {'<': a < b, '<=': a <= b, '>': a > b, '>=': a >= b, '==': a == b, '!=': a != b}[k]
def wands(line):       # the wand texts of a line
    out = []
    for m in re.finditer(r'--\*', line):
        i = m.start() - 1
        while line[i] == ' ': i -= 1
        d, j = 0, i
        while True:
            d += {')': 1, '(': -1}.get(line[j], 0)
            if d == 0: break
            j -= 1
        k = m.end()
        while line[k] == ' ': k += 1
        d, l = 0, k
        while True:
            d += {'(': 1, ')': -1}.get(line[l], 0)
            if d == 0: break
            l += 1
        out.append(line[j:l + 1])
    return out
def norm(w):
    m = re.match(r'\(acc\(PW_nodes__\d+\((\w+)\), write\)', w); a = m.group(1)
    b = re.search(r'--\* \(acc\(PW_nodes__\d+\((\w+)\), write\)', w).group(1)
    if a == b: return None      # the entry wand W(v, w_h): names differ always
    s = re.sub(r'\b%s\b' % a, 'AAA', w); s = re.sub(r'\b%s\b' % b, 'BBB', s)
    return re.sub(r'\b(?:w_[gn](\d+)_\d+|e(\d+))\b', lambda m: 'G' + (m.group(1) or m.group(2)), s)
def split_side(e):    # acc && REST -> REST
    if e[0] == 'fn' and e[1] == 'acc': return ('id', 'true')
    assert e[0] == '&&' and e[1][0] == 'fn' and e[1][1] == 'acc', e[0]
    return e[2]
def ren(e):
    if isinstance(e, tuple):
        if e == ('id', 'AAA'): return ('id', '@A')
        if e == ('id', 'BBB'): return ('id', '@B')
        return tuple(ren(x) for x in e)
    return e
R = random.Random(7)
VAL = [0, 1, 2, 3, 4, 5, 7, 9, 10, 11, -1, -2, 100, 999, 32767, 32768, 65536, 2**30, MAX, MAX - 1, MAX - 2, MIN, MIN + 1, 46341]
stat = dict(functions=0, sides=0, evals=0, ub=0, true=0, giveback=0, wandtexts=0)
bad = 0
for j in sorted(D.glob('f*.json'), key=lambda p: int(p.stem[1:])):
    vp = V / (j.stem + '.vpr')
    if not vp.exists(): print(j.stem, 'NO VPR'); bad += 1; continue
    meths = re.split(r'(?m)^method ', vp.read_text())[1:]
    cl = json.loads(j.read_text())
    for q, (wh, th) in enumerate(cl):
        ms = [m for m in meths if re.match(r'\w*f%d(__\w*)?\(' % q, m) and '--*' in m]
        if len(ms) != 1: print(j.stem, q, 'methods', len(ms), [m[:30] for m in meths]); bad += 1; continue
        lines = ms[0].split('\n')
        texts = set()
        for l in lines:
            for w in (wands(l) if '--*' in l else []):
                n = norm(w); stat['wandtexts'] += 1
                if n: texts.add(n)
        if len(texts) != 1: print(j.stem, q, 'DIFFERENT WAND TEXTS', len(texts)); bad += 1; continue
        t = parse(texts.pop()); assert t[0] == '--*'
        L, Rr = ren(split_side(t[1])), ren(split_side(t[2]))
        gb = [l for l in lines if re.match(r'\s*assert ', l) and 'pg_nodes_count' in l and 'w_c_' in l and 'perm(' not in l and '--*' not in l and re.search(r'w_g\d', l + ' w_g0')]
        gtxt = None
        for l in gb:
            s = l.strip()[7:]
            s = re.sub(r'\bw_c_\d+\b', 'AAA', s); s = re.sub(r'\bw_g(\d+)_\d+\b', r'G\1', s)
            e = ren(parse(s))
            if gtxt is None: gtxt = e
        def strip_pg(e): return tuple(strip_pg(x) for x in e) if isinstance(e, tuple) else (e.replace('pgw_', 'pg_') if isinstance(e, str) else e)
        if gtxt is None or gtxt != strip_pg(L): print(j.stem, q, 'GIVE-BACK ROW DIFFERS', len(gb)); bad += 1
        else: stat['giveback'] += 1
        asg = {}
        for l in lines:
            if 'package' in l: break
            m = re.match(r'\s*w_g(\d+)_\d+ := (.*)$', l)
            if m: asg[int(m.group(1))] = parse(m.group(2))
        stat['functions'] += 1
        for side, em, cc in (('L', L, wh), ('R', Rr, th)):
            stat['sides'] += 1; n = 0
            for _ in range(400):
                env = dict(i=R.choice([0, 0, 1, 1, 2, 2, 3, 7, MAX]), k=R.choice([0, 1, 3, 4, 5, 5, 6, 1000]), A=R.choice(VAL), B=R.choice(VAL))
                names = {}
                def ids(e):
                    if isinstance(e, tuple):
                        if e[0] == 'id': names[e[1]] = 1
                        for x in e[1:]: ids(x)
                for e in asg.values(): ids(e)
                loc = dict(env)
                for nm in names:
                    m = re.match(r'(?:v_)?([ik])(?:__\d+)?$', nm)
                    if m: loc[nm] = env[m.group(1)]
                for g, e in asg.items(): env['G%d' % g] = ev(e, loc, 'L')
                try: want = bool(ref(cc, env))
                except UB: want = False; stat['ub'] += 1
                try: got = bool(ev(em, env, side))
                except Undef: got = 'UNDEFINED'
                stat['evals'] += 1; stat['true'] += want
                if got != want:
                    bad += 1; n += 1
                    if n == 1: print(j.stem, q, side, 'want', want, 'got', got, {x: env[x] for x in 'ikAB'})
print(stat, 'PROBLEMS', bad)
