#!/usr/bin/env python3
# Differential of Part O: random programs with a set h of functions, some declared by spec-only code, one use of h each.
# erased = the program without the spec-only declarations.  Each program is compiled both ways; the erased value of
# the probe is read from a first run and asserted in both.  Outcomes: same | refused (the spec-only name error) |
# DIFF (anything else: the ghost program differs from the erased one without naming a spec-only function).
# usage: diff.py bindir count seed [g++]
import os, random, re, subprocess, sys, tempfile, concurrent.futures, collections
S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b/build/m5b/s3'
O = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/m5b-fork-o'
bindir, count, seed = sys.argv[1], int(sys.argv[2]), int(sys.argv[3])
gpp = len(sys.argv) > 4 and sys.argv[4] == 'g++'
env = dict(os.environ, EDG_BASE=O + '/bases/docker/dev-env/gcc')
MODE = (['--g++'] if gpp else ['--clang_version=210108']) + ['--c++20', '--no_defer_parse_function_templates',
                                                            '--instantiate=used']
TYPES = ['int', 'long', 'unsigned', 'double', 'int *', 'long *', 'S', 'A::T', 'long long', 'char']
ARGS = {'int': '1', 'long': '1L', 'unsigned': '1u', 'double': '1.0', 'int *': '(int *)nullptr',
        'long *': '(long *)nullptr', 'S': 'S{}', 'A::T': 'A::T{}', 'long long': '1LL', 'char': "'c'", 'short': '(short)1',
        'float': '1.0f', 'char *': '(char *)nullptr',
        'FG': 'FG{}', 'M::FM': 'M::FM{}', 'K::FK': 'K::FK{}'}
ARGT = list(ARGS)

def gen(rng):
    # distinct signatures: no redeclaration conflicts between the declarations.
    sigs = [(t,) for t in TYPES + ['FG', 'M::FM', 'K::FK']] + [(a, b) for a in ['int', 'long', 'S', 'A::T', 'double'] for b in ['int', 'long', 'double']]
    rng.shuffle(sigs)
    ndecl = rng.randint(2, 5)
    nghost = rng.randint(1, max(1, ndecl - 1)) if rng.random() < 0.92 else ndecl
    kinds = ['ghost'] * nghost + ['real'] * (ndecl - nghost)
    rng.shuffle(kinds)
    two = rng.random() < 0.15
    sigs = [s for s in sigs if len(s) == (2 if two else 1)] if two else [s for s in sigs if len(s) == 1]
    decls = []
    for i, k in enumerate(kinds):
        sig = sigs[i]
        where = rng.choice(['g'] * 5 + ['M', 'K'] * 2 + ['P'] + (['A'] if any(t == 'A::T' for t in sig) else []) * 3)
        when = rng.choice([0] * 5 + [1, 2])
        params = ', '.join('%s p%d' % (t, j) for j, t in enumerate(sig))
        deleted = rng.random() < 0.08
        noex = ' noexcept' if rng.random() < 0.4 else ''
        if k == 'real':
            d = ('constexpr int h(%s)%s = delete;' % (params, noex)) if deleted else \
                'constexpr int h(%s)%s { return %d; }' % (params, noex, 10 + i)
        else:
            body = '= delete' if deleted else '{ return 90; }'
            d = 'GHOST(int h(%s)%s %s)' % (params, noex, body)
        if where == 'P':
            when = 0
        if where != 'g':
            d = 'namespace %s { %s }' % (where, d)
        decls.append((when, where, k, d, sig))
    nparm = 2 if two else 1
    # the argument type of the use: often the type of a parameter of some declaration
    def argtype():
        if rng.random() < 0.6:
            return rng.choice(decls)[4][0]
        return rng.choice(ARGT)
    X = argtype()
    Y = rng.choice(['int', 'long', 'double']) if two else None
    sig0 = rng.choice(decls)[4]
    P0 = sig0[0] if rng.random() < 0.8 else rng.choice(ARGT)
    args = ARGS[X] + (', ' + ARGS[Y] if two else '')
    targs = 't' + (', u' if two else '')
    tparams = 'class T' + (', class U' if two else '')
    params = 'T t' + (', U u' if two else '')
    atys = X + (', ' + Y if two else '')
    ptys = ', '.join(sig0) if len(sig0) == nparm else P0
    if len(ptys.split(', ')) != nparm:
        ptys = ', '.join([P0] * nparm)
    TU = 'T' + (', U' if two else '')
    uses = {
        'req_call': ('template <%s> constexpr int f(%s) { if constexpr (requires { h(%s); }) { return h(%s); } else { return -1; } }'
                     % (tparams, params, targs, targs), 'f(%s)' % args),
        'sfinae': ('template <%s> constexpr auto f(%s, int) -> decltype(h(%s)) { return h(%s); }\n'
                   'template <%s> constexpr int f(%s, long) { return -1; }' % (tparams, params, targs, targs, tparams, params),
                   'f(%s, 0)' % args),
        'concept': ('template <%s> concept C = requires(%s) { h(%s); };' % (tparams, params, targs), 'C<%s>' % atys),
        'noexc': ('template <%s> constexpr int f(%s) { if constexpr (requires { h(%s); }) { return noexcept(h(%s)); } else { return -1; } }'
                  % (tparams, params, targs, targs), 'f(%s)' % args),
        'plain': ('', 'h(%s)' % args),
        'plain_tmpl': ('template <%s> constexpr int f(%s) { return h(%s); }' % (tparams, params, targs), 'f(%s)' % args),
        'nondep': ('template <class Z> constexpr int f(Z) { return h(%s); }' % args, 'f(0)'),
        'cast': ('template <%s> constexpr bool r() { return requires { static_cast<int (*)(%s)>(h); }; }' % (tparams, TU),
                 'r<%s>()' % ptys),
        'addr': ('template <%s> constexpr bool r() { return requires { static_cast<int (*)(%s)>(&h); }; }' % (tparams, TU),
                 'r<%s>()' % ptys),
        'deduce': ('template <class V, %s> constexpr int g(int (*)(V%s), T) { return 1; }\n'
                   'template <class T> constexpr bool r(T t) { return requires { g(h, t); }; }'
                   % ('class T', ', int' if two else ''), 'r(1)'),
        'deduce_any': ('template <class F> constexpr int g(F, int) { return 1; }\n'
                       'template <class T> constexpr bool r(T t) { return requires { g(h, t); }; }', 'r(1)'),
        'argument': ('constexpr int g(int (*p)(%s)) { return 1; }\n'
                     'template <class Z> constexpr bool r() { return requires { g(h); }; }' % ptys, 'r<int>()'),
        'targ': ('template <int (*F)(%s)> struct W { static constexpr int v = 1; };\n'
                 'template <class Z> constexpr bool r() { return requires { W<h>::v; }; }' % ptys, 'r<int>()'),
        'auto_addr': ('template <class Z> constexpr bool r() { return requires { [] { auto p = &h; }; decltype(&h){}; }; }', 'r<int>()'),
        'paren': ('template <%s> constexpr int f(%s) { if constexpr (requires { (h)(%s); }) { return (h)(%s); } else { return -1; } }'
                  % (tparams, params, targs, targs), 'f(%s)' % args),
        'defarg': ('template <%s> constexpr int g(int (*p)(%s) = h) { return 1; }\n'
                   'template <%s> constexpr bool r() { return requires { g<%s>(); }; }' % (tparams, TU, tparams, TU), 'r<%s>()' % ptys),
    }
    weights = {'req_call': 6, 'sfinae': 4, 'concept': 4, 'noexc': 2, 'plain': 3, 'plain_tmpl': 3, 'nondep': 2,
               'cast': 3, 'addr': 1, 'deduce': 3, 'deduce_any': 1, 'argument': 2, 'targ': 1, 'auto_addr': 1,
               'paren': 1, 'defarg': 1}
    use = rng.choices(list(weights), weights=list(weights.values()))[0]
    tmpl, expr = uses[use]
    lines = ['#ifdef ERASED', '#define GHOST(...)', '#else', '#define GHOST(...) [[edg::r_ghost(__VA_ARGS__)]];',
             '#endif', 'struct S { };', 'namespace A { struct T { }; }', 'namespace M { }', 'namespace K { }', 'namespace P { }']
    # Friends that only argument-dependent lookup finds, in classes convertible to int.
    friends = {}
    for cls, ns in (('FG', None), ('FM', 'M'), ('FK', 'K')):
        body = 'constexpr operator int() const { return 0; }'
        if rng.random() < 0.5:
            sig = rng.choice(['%s' % cls, 'const %s &' % cls, '%s, int' % cls if two else 'const %s &' % cls])
            body += ' friend constexpr int h(%s) { return %d; }' % (sig, 30 + len(friends))
            friends[cls] = True
        d = 'struct %s { %s };' % (cls, body)
        friends[cls + '_decl'] = d if ns is None else 'namespace %s { %s }' % (ns, d)
    lines += [friends[c + '_decl'] for c in ('FG', 'FM', 'FK')]
    lines += [d for w, wh, _, d, _ in decls if w == 0 and wh == 'P']
    # using-directives inside M and K (to namespaces of the program)
    for ns in ('M', 'K'):
        if rng.random() < 0.25:
            lines.append('namespace %s { using namespace P; }' % ns)
        if rng.random() < 0.1:
            lines.append('namespace %s { inline namespace I { using namespace A; } }' % ns)
    lines += [d for w, wh, _, d, _ in decls if w == 0 and wh != 'P']
    nsm = [w for _, w, _, _, _ in decls]
    directive = []
    if 'M' in nsm:
        directive.append('using namespace M;')
    ndk = [(w, k) for w, wh, k, _, _ in decls if wh == 'K']
    inblock = False
    if ndk:
        if any(w == 0 for w, k in ndk):
            if rng.random() < 0.6:
                directive.append('using K::h;')
            else:
                directive.append('using namespace K;')
        else:
            directive.append('using namespace K;')
    lines += directive
    # The place of the use: the global scope, a namespace with its own declarations, or a namespace with a
    # using-declaration of the name from a namespace (or the global scope).
    place = rng.choice(['g'] * 4 + ['M', 'K', 'U', 'U', 'UB'])
    if place in ('M', 'K'):
        tmpl = 'namespace %s {\n%s\n}' % (place, tmpl)
        probe = 'namespace %s { constexpr int probe0 = %s; }\nconstexpr int probe = %s::probe0;' % (place, expr, place)
        probe_is_in = place
    elif place in ('U', 'UB'):
        have = [w for _, w, _, _, _ in decls if w in ('M', 'K')]
        src_ns = rng.choice(have * 3 + ['M', 'K', ''])
        own = 'constexpr int h(float) { return 40; }' if rng.random() < 0.5 else ''
        using = 'using %s::h;' % src_ns
        tmpl = 'namespace U { %s\n%s\n%s\n}' % (own, using, tmpl)
        probe = 'namespace U { constexpr int probe0 = %s; }\nconstexpr int probe = U::probe0;' % expr
    else:
        probe = 'constexpr int probe = %s;' % expr
    lines.append(tmpl)
    lines += [d for w, _, _, d, _ in decls if w == 1]
    lines.append(probe)
    lines += [d for w, _, _, d, _ in decls if w == 2]
    return use + '/' + place, '\n'.join(lines) + '\n'

def run(path, erased):
    cmd = [bindir + '/cpfe', '--no_wrap_diagnostics', '--no_code_gen'] + MODE + (['-DERASED'] if erased else []) + [path]
    p = subprocess.run(cmd, capture_output=True, text=True, env=env, cwd=os.path.dirname(path), timeout=60)
    return p.returncode, p.stdout + p.stderr

def one(i):
    rng = random.Random(seed * 1000003 + i)
    use, src = gen(rng)
    d = '%s/o2/diff/%s%d' % (S, 'g' if gpp else 'c', seed)
    path = '%s/p%d.cpp' % (d, i)
    open(path, 'w').write(src + 'static_assert(probe == -999999);\n')
    rc, out = run(path, True)
    m = re.findall(r'the final comparison was (-?\d+) == -999999', out)
    errs = len(re.findall(r': error:', out))
    erased_ok = len(m) == 1 and errs == 1
    val = m[0] if erased_ok else '0'
    open(path, 'w').write(src + 'static_assert(probe == %s);\n' % val)
    rc_g, out_g = run(path, False)
    out_e = out
    if 'is spec-only' in out_g:
        res = 'refused_erased_ok' if erased_ok else 'refused_erased_rejects'
    elif 'spec-only code cannot redeclare it' in out_g:
        res = 'refused_redeclares_a_friend'
    elif rc_g == 0:
        res = 'same_accept' if erased_ok else 'DIFF_accepts_what_erased_rejects'
        if not erased_ok and re.search(r'has no member "h"|identifier "h" is undefined|"h" is not a member|not a member of|the global scope has no "h"', out_e):
            res = 'accepts_using_no_member'
    else:
        res = 'same_reject' if not erased_ok else 'DIFF'
    if 'internal error' in out_g or 'assertion failed at' in out_g or rc_g < 0:
        res = 'CRASH_' + res
    return i, use, res, path

os.makedirs('%s/o2/diff/%s%d' % (S, 'g' if gpp else 'c', seed), exist_ok=True)
tot = collections.Counter(); per = collections.defaultdict(collections.Counter); bad = []
with concurrent.futures.ThreadPoolExecutor(2) as ex:
    for i, use, res, path in ex.map(one, range(count)):
        tot[res] += 1; per[use][res] += 1
        if 'DIFF' in res or 'CRASH' in res:
            bad.append((res, use, path))
print('mode', 'g++' if gpp else 'clang (CM)', 'seed', seed, 'count', count, dict(tot))

for b in bad[:25]:
    print('  BAD', *b)
