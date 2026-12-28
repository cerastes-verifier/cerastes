"""Edge table of the escape walk (record 0041 item 3, record 0078 item 11): per carrier x object, which globals program_start states."""
import os
import re
import subprocess
import sys

S = '/home/matt/Documents/cerastes/cerastes/.claude/worktrees/s15/build/s15/s4'
D = S + '/edg-backend-b'
OUT = D + '/edges'
os.makedirs(OUT, exist_ok=True)

TYPES = '''#include <cerastes.h>
struct S { int *m; int n; };
struct SA { int *a[2]; };
struct N { S s; };
'''

# object reached: (declarations, address expression, type of the pointer, global names that must be unknown when reached)
OBJ = {
    'scalar': ('static int g = 5;\n', '&g', 'int *', ['g']),
    'struct': ('static int q = 1;\nstatic S st = {&q, 2};\n', '&st', 'S *', ['st', 'q']),
    'array': ('static int arr[2] = {1, 2};\n', 'arr', 'int *', ['arr']),
    'ptrglobal': ('static int g = 5;\nstatic int *gq = &g;\n', '&gq', 'int **', ['gq', 'g']),
    'fncell': ('static void f() {}\nstatic void (*fp)() = f;\n', '&fp', 'PFN *', ['fp']),
}

# read-only block kinds holding the address X: (declaration with {L} linkage, the address expression of the block, pointer type of it)
RO = {
    'struct': ('struct KS { T m; int n; };\n{L} const KS k = {{X}, 1};\n', '&k', 'const KS *'),
    'table': ('{L} {Tc} k[1] = {{X}};\n', 'k', '{Tc} *'),
    'arrstruct': ('struct KS { T m; int n; };\n{L} const KS k[1] = {{{X}, 1}};\n', 'k', 'const KS *'),
    'memberarray': ('struct KM { T a[2]; };\n{L} const KM k = {{{X}, {X}}};\n', '&k', 'const KM *'),
    'nested': ('struct KS { T m; int n; };\nstruct KN { KS s; };\n{L} const KN k = {{{X}, 1}};\n', '&k', 'const KN *'),
    'matrix': ('{L} {Tc} k[1][1] = {{{X}}};\n', 'k', '{Tc} (*)[1]'),
}


def tdef(objty):
    # T = the pointer member type for the object's address
    return objty


def ptr_decl(ty, name):
    # 'const KS *' + name, also arrays of function type
    if '(*)[1]' in ty:
        return ty.replace('(*)[1]', '(*%s)[1]' % name)
    return '%s%s' % (ty if ty.endswith('*') else ty + ' ', name)


def const_ptr_decl(ty, name):
    if '(*)[1]' in ty:
        return ty.replace('(*)[1]', '(*const %s)[1]' % name)
    return '%s const %s' % (ty, name)


def make_ro(kind, obj, lk):
    odecl, x, oty, names = OBJ[obj]
    t = tdef(oty)
    tc = t + 'const'
    text, addr, pty = RO[kind]
    text = text.replace('{L}', lk).replace('{Tc}', tc).replace('{X}', x).replace('{{', '{').replace('}}', '}') \
        if False else text.replace('{L}', lk).replace('{Tc}', tc).replace('{X}', x)
    text = text.replace('T m;', t + ' m;').replace('T a[2];', t + ' a[2];')
    pty = pty.replace('{Tc}', tc)
    pre = 'using PFN = void (*)();\n' if t == 'PFN *' else ''
    return pre + odecl + text, addr, pty, names


def mutable_direct(kind, obj):
    odecl, x, oty, names = OBJ[obj]
    t = tdef(oty)
    tc = t + 'const'
    pre = 'using PFN = void (*)();\n' if t == 'PFN *' else ''
    body = {
        'scalar': '%s e = %s;\n' % (t, x),
        'struct': 'struct E { %s m; };\nE e = {%s};\n' % (t, x),
        'table': '%s e[1] = {%s};\n' % (t, x),
        'arrstruct': 'struct E { %s m; };\nE e[1] = {{%s}};\n' % (t, x),
        'matrix': '%s e[1][1] = {{%s}};\n' % (t, x),
        'memberarray': 'struct E { %s a[2]; };\nE e = {{%s, %s}};\n' % (t, x, x),
        'nested': 'struct I { %s m; };\nstruct E { I i; };\nE e = {{%s}};\n' % (t, x),
    }[kind]
    return pre + odecl + body, names


probes = []  # (name, source, must_be_unknown, expect: 'unknown' or 'known')

# 1. external mutable carriers hold the address directly
for obj in OBJ:
    for kind in ['scalar', 'struct', 'table', 'arrstruct', 'matrix', 'memberarray', 'nested']:
        body, names = mutable_direct(kind, obj)
        probes.append(('mut_%s_%s' % (kind, obj), body, names, 'unknown'))
# 2. read-only block, external itself (const with `extern`)
for obj in OBJ:
    for kind in RO:
        text, addr, pty, names = make_ro(kind, obj, 'extern')
        probes.append(('extro_%s_%s' % (kind, obj), text, names, 'unknown'))
# 3. static read-only block behind an external (a) pointer, an external (b) pointer, and through pp to a static (b) pointer; plus the internal controls
for obj in OBJ:
    for kind in RO:
        text, addr, pty, names = make_ro(kind, obj, 'static')
        probes.append(('a_ext_%s_%s' % (kind, obj), text + 'extern %s = %s;\n' % (const_ptr_decl(pty, 'p'), addr), names, 'unknown'))
        probes.append(('b_ext_%s_%s' % (kind, obj), text + '%s = %s;\n' % (ptr_decl(pty, 'gp'), addr), names, 'unknown'))
        probes.append(('pp_%s_%s' % (kind, obj), text + 'static %s = %s;\n%s = &gp;\n' % (ptr_decl(pty, 'gp'), addr, ptr_decl(pty + '*' if '(*)' not in pty else pty, 'pp').replace('(*pp)[1]', '(**pp)[1]')), names, 'unknown'))
        probes.append(('ctl_static_%s_%s' % (kind, obj), text + 'static %s = %s;\n' % (ptr_decl(pty, 'gp'), addr), names, 'known'))

# 4. chains: external pointer -> static struct table -> pointer global -> struct -> member
chain = '''static int q = 1;
static int *gq = &q;
struct KP { int **pp; };
static const KP k = {&gq};
'''
probes.append(('chain_b_ro_gq', chain + 'const KP *gp = &k;\n', ['gq', 'q'], 'unknown'))
probes.append(('chain_a_ro_gq', chain + 'extern const KP *const p = &k;\n', ['gq', 'q'], 'unknown'))
chain3 = '''static int q = 1;
static int *gq = &q;
struct KP { int **pp; };
static const KP k1 = {&gq};
static const KP *g1 = &k1;
struct KQ { const KP **pp; };
static const KQ k2 = {&g1};
'''
probes.append(('chain3_b', chain3 + 'const KQ *gp = &k2;\n', ['g1', 'gq', 'q'], 'unknown'))
probes.append(('chain3_a', chain3 + 'extern const KQ *const p = &k2;\n', ['g1', 'gq', 'q'], 'unknown'))
# order reversed: the external carrier and the external block are declared before the block's definition
probes.append(('fwd_extern_b', 'struct KS { int *m; int n; };\nextern const KS k;\nconst KS *gp = &k;\nstatic int g = 5;\nconst KS k = {&g, 1};\n', ['g'], 'unknown'))
probes.append(('fwd_extern_a', 'struct KS { int *m; int n; };\nextern const KS k;\nextern const KS *const p = &k;\nstatic int g = 5;\nconst KS k = {&g, 1};\n', ['g'], 'unknown'))
# a cycle: gp -> k -> gp
probes.append(('cycle', 'struct KS { int *m; const KS **back; };\nextern const KS *gp;\nstatic int g = 5;\nstatic const KS k = {&g, &gp};\nconst KS *gp = &k;\n', ['g'], 'unknown'))

# 5. blocks that hold a function pointer (read in the second pass)
F = 'static void f() {}\nstatic int g = 5;\nstruct F { int *m; void (*fn)(); };\n'
probes.append(('fn_mut_ext', F + 'F e = {&g, f};\n', ['g'], 'unknown'))
probes.append(('fn_extro', F + 'extern const F k = {&g, f};\n', ['g'], 'unknown'))
probes.append(('fn_b_ext', F + 'static const F k = {&g, f};\nconst F *gp = &k;\n', ['g'], 'unknown'))
probes.append(('fn_a_ext', F + 'static const F k = {&g, f};\nextern const F *const p = &k;\n', ['g'], 'unknown'))
probes.append(('fn_b_arr', F + 'static const F k[1] = {{&g, f}};\nconst F *gp = k;\n', ['g'], 'unknown'))
probes.append(('fn_a_arr', F + 'static const F k[1] = {{&g, f}};\nextern const F *const p = k;\n', ['g'], 'unknown'))
probes.append(('fn_pp', F + 'static const F k = {&g, f};\nstatic const F *gp = &k;\nconst F **pp = &gp;\n', ['g'], 'unknown'))
probes.append(('fn_ctl_static', F + 'static const F k = {&g, f};\nstatic const F *gp = &k;\n', ['g'], 'known'))
probes.append(('fn_late_q', 'static void f() {}\nstatic int q = 1;\nstatic int *gq = &q;\nstruct F { int **m; void (*fn)(); };\nstatic const F k = {&gq, f};\nconst F *gp = &k;\n', ['gq', 'q'], 'unknown'))

# 6. a static local is not reachable
probes.append(('local_static', 'static int g = 5;\nstatic void h() { static int *sp = &g; }\n', ['g'], 'known'))


KS = 'struct KS { int *m; int n; };\nstatic int g = 5;\n'
probes.append(('inl_extro', KS + 'inline const KS k = {&g, 1};\n', ['g'], 'unknown'))
probes.append(('inl_constexpr_extro', KS + 'inline constexpr KS k = {&g, 1};\n', ['g'], 'unknown'))
probes.append(('externc_a', KS + 'static const KS k = {&g, 1};\nextern "C" const KS *const p = &k;\n', ['g'], 'unknown'))
probes.append(('externc_block_a', KS + 'static const KS k = {&g, 1};\nextern "C" { extern const KS *const p = &k; }\n', ['g'], 'unknown'))
probes.append(('ns_a', KS + 'static const KS k = {&g, 1};\nnamespace n { extern const KS *const p = &k; }\n', ['g'], 'unknown'))
probes.append(('decl_extern_a', KS + 'static const KS k = {&g, 1};\nextern const KS *const p;\nconst KS *const p = &k;\n', ['g'], 'unknown'))
probes.append(('decl_extern_table_a', 'static int g = 5;\nstatic int *const tab[1] = {&g};\nextern int *const *const pt;\nint *const *const pt = tab;\n', ['g'], 'unknown'))
probes.append(('constexpr_extern_a', KS + 'static const KS k = {&g, 1};\nextern constexpr const KS *p = &k;\n', ['g'], 'unknown'))
probes.append(('anon_a', KS + 'static const KS k = {&g, 1};\nnamespace { extern const KS *const p = &k; }\n', ['g'], 'known'))
probes.append(('anon_b', KS + 'static const KS k = {&g, 1};\nnamespace { const KS *gp = &k; }\n', ['g'], 'known'))
probes.append(('const_plain_a', KS + 'static const KS k = {&g, 1};\nconst KS *const p = &k;\n', ['g'], 'known'))
probes.append(('p_of_p_ext', KS + 'static const KS k = {&g, 1};\nstatic const KS *const p = &k;\nextern const KS *const p2 = p;\n', ['g'], 'unknown'))
probes.append(('p_of_p_b', KS + 'static const KS k = {&g, 1};\nstatic const KS *const p = &k;\nconst KS *gp = p;\n', ['g'], 'unknown'))
probes.append(('addr_of_p', KS + 'static const KS k = {&g, 1};\nstatic const KS *const p = &k;\nconst KS *const *pp = &p;\n', ['g'], 'unknown'))
probes.append(('static_local_a', KS + 'static void h() { static const KS k = {&g, 1}; static const KS *const p = &k; }\n', ['g'], 'known'))
probes.append(('sl_ext_fn_a', KS + 'void h() { static const KS k = {&g, 1}; static const KS *const p = &k; }\n', ['g'], 'known'))

only = sys.argv[1] if len(sys.argv) > 1 else ''
binary = sys.argv[2] if len(sys.argv) > 2 else D + '/bin/cerastes'
tag = sys.argv[3] if len(sys.argv) > 3 else 'fix'
pat = re.compile(r'GB_(\w+?)__\d+\(\)[^=;]{0,60}?\.v_\w+ == (?!loc\(block_of|null\) \|\|)')
env = dict(os.environ)
env.pop('CERASTES_JOBS', None)


def run(p):
    name, body, must, expect = p
    src = '%s/%s.cpp' % (OUT, name)
    with open(src, 'w') as fh:
        fh.write(TYPES + body + 'int main() { return 0; }\n')
    vpr = '%s/%s.%s.vpr' % (OUT, name, tag)
    for x in (vpr, vpr + '.map'):
        if os.path.exists(x):
            os.remove(x)
    r = subprocess.run(['timeout', '120', binary, 'verify', src, '--std=c++20', '--cerastes_verify_selftest=silicon_timeout', '--keep-vpr=' + vpr],
                       capture_output=True, text=True)
    text = r.stdout + r.stderr
    if not os.path.exists(vpr):
        m = re.search(r'error #([\w-]+): (.{0,120})', text)
        return (name, 'refused', m.group(1) + ' | ' + m.group(2) if m else text.strip()[:200], expect, must)
    lines = open(vpr).read().split('\n')
    start = next(i for i, l in enumerate(lines) if l.startswith('method program_start'))
    known = set()
    for l in lines[start:]:
        if l.startswith('{') or l.startswith('method ') and not l.startswith('method program_start'):
            break
        if l.startswith('  ensures'):
            known.update(pat.findall(l))
    bad = sorted(set(must) & known) if expect == 'unknown' else sorted(set(must) - known)
    return (name, 'ok' if not bad else 'WRONG', 'known=' + ','.join(sorted(known)) + (' BAD=' + ','.join(bad) if bad else ''), expect, must)


from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(4) as ex:
    res = list(ex.map(run, [p for p in probes if only in p[0]]))
for r in res:
    print('%-34s %-8s %-8s must=%-10s %s' % (r[0], r[1], r[3], ','.join(r[4]), r[2]))
import collections
print(collections.Counter(r[1] for r in res))
