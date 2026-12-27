#!/usr/bin/env python3
"""Table 1: where the front end's IL loses the operand of sizeof / _Alignof / __typeof__ / decltype.
usage: lost.py <workdir> <cerastes-fe> <repo-root>   writes probes/*.{c,cpp}, il/*.il, raw.tsv"""
import os, re, subprocess, sys, collections

WORK, FE, W = sys.argv[1], sys.argv[2], sys.argv[3]

def env():
    out = subprocess.run(['bash', '-c', '. %s/build/env.sh; printf "%%s\\n%%s\\n%%s\\n" "$EDG_CLANG_VER_SCRAPE" "$EDG_CLANG_INCL_SCRAPE" "$EDG_CLANG_CINCL_SCRAPE"' % W],
                         capture_output=True, text=True, check=True).stdout.split('\n')
    return out[0], out[1], out[2]

VER, CXXINC, CINC = env()
ENV = dict(os.environ)
for _l in subprocess.run(['bash', '-c', '. %s/build/env.sh; env -0' % W], capture_output=True, text=True, check=True).stdout.split('\0'):
    if '=' in _l:
        k, v = _l.split('=', 1); ENV[k] = v

def run_il(path, lang):
    inc = CINC if lang == 'c' else CXXINC
    args = [FE, '--clang_version=' + VER]
    args += ['--sys_include=' + d for d in inc.split(':') if d]
    args += ['--sys_include=' + W + '/include', '--c23' if lang == 'c' else '--c++20', '--il_display', path]
    p = subprocess.run(args, capture_output=True, text=True, timeout=120, env=ENV)
    return p.returncode, p.stdout + p.stderr

HDR = re.compile(r'^(file-scope|func-scope) ([\w-]+)@([0-9a-f]+)')
REF = re.compile(r'(?:file-scope|func-scope) [\w-]+@([0-9a-f]+)')
FIELD = re.compile(r'^(\s*)([^:]+?):(\s+(.*))?$')

def parse(text):
    ents = collections.OrderedDict()
    cur = None
    pending = None
    for line in text.split('\n'):
        m = HDR.match(line)
        if m:
            cur = {'kind': m.group(2), 'region': m.group(1), 'fields': [], 'addr': m.group(3)}
            ents[m.group(3)] = cur
            pending = None
            continue
        if cur is None:
            continue
        if line == '':
            cur = None
            continue
        f = FIELD.match(line)
        if f:
            val = f.group(4) or ''
            if val == '':
                pending = f.group(2)
            else:
                pending = None
            cur['fields'].append((f.group(2), val))
        elif pending is not None:
            cur['fields'].append((pending, line.strip()))
            pending = None
    return ents

def get(e, name):
    for n, v in e['fields']:
        if n == name:
            return v
    return None

def reverse(ents):
    rev = collections.defaultdict(list)
    for a, e in ents.items():
        for n, v in e['fields']:
            for t in REF.findall(v):
                if t in ents:
                    rev[t].append((a, n))
    return rev

def label(ents, a):
    e = ents[a]
    k = e['kind']
    if k == 'expr-node':
        kind = get(e, 'kind')
        if kind == 'enk_operation':
            return 'expr(' + (get(e, 'operation.kind') or '?') + ')'
        if kind == 'enk_sizeof' or kind == 'enk_alignof':
            return 'expr(%s,is_type=%s)' % (kind, get(e, 'is_type'))
        return 'expr(%s)' % kind
    if k == 'type':
        nm = get(e, 'kind') or ''
        tk = get(e, 'variant.typeref.kind') or get(e, 'typeref.kind') or ''
        return 'type(%s%s)' % (nm, (',' + tk) if tk else '')
    return k

def climb(ents, rev, start):
    """every terminal holder above the marker: walk up through expr-nodes and constants."""
    ends = []
    seen = set()
    stack = [(start, False)]
    while stack:
        a, via_constant_expr = stack.pop()
        if (a, via_constant_expr) in seen:
            continue
        seen.add((a, via_constant_expr))
        e = ents[a]
        refs = [r for r in rev.get(a, []) if not (r[1] == 'next' and ents[r[0]]['kind'] != 'expr-node')]
        if not refs:
            ends.append('orphan:%s%s' % (e['kind'], '(const with expr)' if via_constant_expr else ''))
            continue
        for (r, field) in refs:
            x = ents[r]
            k = x['kind']
            if k == 'expr-node':
                stack.append((r, via_constant_expr))
            elif k == 'constant':
                stack.append((r, via_constant_expr or field == 'expr'))
            elif k == 'local-expr-node-ref':
                for n, v in x['fields']:
                    if 'referrer' in n:
                        m = REF.findall(v)
                        what = ''
                        if m and m[0] in ents:
                            what = ents[m[0]]['kind']
                        ends.append('scope-ref[%s]' % n)
            else:
                ends.append('%s.%s' % (label(ents, r), field) + (' (via constant.expr)' if via_constant_expr else ''))
    return sorted(set(ends))

def analyse(text, marker):
    ents = parse(text)
    rev = reverse(ents)
    marks = []
    for a, e in ents.items():
        if e['kind'] != 'expr-node':
            continue
        if marker == 'generic' and get(e, 'kind') == 'enk_c11_generic':
            marks.append(a)
        if marker == 'question' and get(e, 'operation.kind') == 'eok_question':
            marks.append(a)
    sizeofs = []
    for a, e in ents.items():
        if e['kind'] == 'expr-node' and get(e, 'kind') in ('enk_sizeof', 'enk_alignof'):
            sizeofs.append((get(e, 'kind'), get(e, 'is_type')))
    chains = []
    for m in marks:
        for c in climb(ents, rev, m):
            if c not in chains:
                chains.append(c)
    return marks, sizeofs, chains

# ---------------------------------------------------------------- probes
C_GLOB = 'int g_x; int *g_p; int g_a;\n'

def operands(lang, scope):
    x, p, a = ('x', 'p', 'a') if scope == 'fn' else ('g_x', 'g_p', 'g_a')
    gen = '_Generic(%s, int: 12345, default: 0L)' % x
    if lang == 'c':
        q = '*(1 ? (void*)(0 && %s) : %s)' % (a, p)
    else:
        q = '(%s ? 12345 : 0L)' % x
    return {'G': (gen, 'generic'), 'Q': (q, 'question')}

# context name -> (scope, needs, template)   {E} = sizeof/alignof expression, {O} = bare operand
EXPR_CTX = [
 ('bound local',                   'fn', 'c cpp', 'char b[{E}]; (void)b;'),
 ('bound static local',            'fn', 'c cpp', 'static char b[{E}]; (void)b;'),
 ('bound typedef local',           'fn', 'c cpp', 'typedef char T[{E}]; T* t = 0; (void)t;'),
 ('bound in cast (local)',         'fn', 'c cpp', 'void* q = (char (*)[{E}])p; (void)q;'),
 ('bound in new type (local)',     'fn', 'cpp',   'char* q = new char[{E}]; (void)q;'),
 ('bound member of local struct',  'fn', 'c cpp', 'struct L {{ char m[{E}]; }}; struct L l; (void)l;'),
 ('bit-field width, local struct', 'fn', 'c cpp', 'struct L {{ unsigned b : {E}; }}; struct L l; (void)l;'),
 ('enumerator, local',             'fn', 'c cpp', 'enum L {{ A = {E} }}; enum L e = A; (void)e;'),
 ('enumerator, local struct',      'fn', 'c cpp', 'struct L {{ enum M {{ A = {E} }} m; }}; struct L l; (void)l;'),
 ('case label',                    'fn', 'c cpp', 'switch (x) {{ case {E}: break; default: break; }}'),
 ('initializer, static local',     'fn', 'c cpp', 'static unsigned long s = {E}; (void)s;'),
 ('initializer, static local aggregate', 'fn', 'c cpp', 'static unsigned long s[2] = {{ {E}, 2 }}; (void)s;'),
 ('initializer, auto variable',    'fn', 'c cpp', 'unsigned long z = {E}; (void)z;'),
 ('initializer, local aggregate',  'fn', 'c cpp', 'unsigned long z[2] = {{ {E}, 2 }}; (void)z;'),
 ('initializer, constexpr local',  'fn', 'c cpp', 'constexpr unsigned long z = {E}; (void)z;'),
 ('auto variable (auto)',          'fn', 'c cpp', 'auto z = {E}; (void)z;'),
 ('auto variable (__auto_type)',   'fn', 'c',     '__auto_type z = {E}; (void)z;'),
 ('expression statement',          'fn', 'c cpp', '(void)({E});'),
 ('call argument',                 'fn', 'c cpp', 'h({E});'),
 ('malloc argument',               'fn', 'c cpp', 'void* m = malloc({E}); (void)m;'),
 ('static_assert, block',          'fn', 'c cpp', 'static_assert({E} > 0, "");'),
 ('static_assert, local struct',   'fn', 'c cpp', 'struct L {{ static_assert({E} > 0, ""); int q; }}; struct L l; (void)l;'),
 ('constant expr in if condition', 'fn', 'c cpp', 'if ({E} > 3) {{ h(1); }}'),
 ('statement-expression bound',    'fn', 'c cpp', 'int r = ({{ char b[{E}]; (void)b; 1; }}); (void)r;'),
 ('compound literal bound',        'fn', 'c',     'void* q = (char[{E}]){{0}}; (void)q;'),
 ('loop annotation (invariant)',   'fn', 'c cpp', 'CERASTES_INVARIANT({E} > 0) while (x > 0) {{ x--; }}'),
 ('check annotation',              'fn', 'c cpp', 'CERASTES_CHECK({E} > 0);'),
 ('decreases annotation',          'fn', 'c cpp', 'CERASTES_DECREASES({E}) while (x > 0) {{ x--; }}'),
 ('template argument, local',      'fn', 'cpp',   'W<{E}> w; (void)w;'),
 ('requires-expression / noexcept','fn', 'cpp',   'bool n = noexcept({E}); (void)n;'),

 ('bound, local union member',     'fn', 'c cpp', 'union U {{ char m[{E}]; int q; }}; union U u; (void)u;'),
 ('bound, nested local struct',    'fn', 'c cpp', 'struct L {{ struct I {{ char m[{E}]; }} i; }}; struct L l; (void)l;'),
 ('bound, anonymous struct in sizeof', 'fn', 'c',  'unsigned long z = sizeof(struct {{ char m[{E}]; }}); (void)z;'),
 ('bound, struct in compound literal', 'fn', 'c',  '(void)(struct {{ char m[{E}]; }}){{0}};'),
 ('bound, parameter of local prototype', 'fn', 'c cpp', 'void lp(char q[{E}]);'),
 ('bound, parameter of local function-pointer type', 'fn', 'c cpp', 'void (*fp)(char q[{E}]) = 0; (void)fp;'),
 ('bound, pointer to array local', 'fn', 'c cpp', 'char (*pa)[{E}] = 0; (void)pa;'),
 ('type operand sizeof(char[E]) in local enum', 'fn', 'c cpp', 'enum L {{ A = sizeof(char[{E}]) }}; enum L e = A; (void)e;'),
 ('designator index, local array', 'fn', 'c',     'char b[9] = {{ [({E}) % 9] = 1 }}; (void)b;'),
 ('case range, local',             'fn', 'c',     'switch (x) {{ case 1 ... ({E}): break; default: break; }}'),
 ('_Alignas on a local',           'fn', 'c cpp', 'alignas({E}) char b[4]; (void)b;'),
 ('alignas on a member, local struct', 'fn', 'c cpp', 'struct L {{ alignas({E}) char m; }}; struct L l; (void)l;'),
 ('aligned attribute, local',      'fn', 'c cpp', 'char b __attribute__((aligned({E}))) = 0; (void)b;'),
 ('default member initializer, local struct', 'fn', 'cpp', 'struct L {{ unsigned long m = {E}; }}; L l; (void)l;'),
 ('default argument, local class member', 'fn', 'cpp', 'struct L {{ void m(unsigned long k = {E}) {{ }} }}; L l; l.m();'),
 ('body of local class member',    'fn', 'cpp',   'struct L {{ unsigned long m(int y) {{ return {E}; }} }}; L l; (void)l;'),
 ('if constexpr condition',        'fn', 'cpp',   'if constexpr ({E} > 3) {{ h(1); }}'),
 ('statement-expression initializer','fn','c cpp', 'int r = ({{ unsigned long z = {E}; (void)z; 1; }}); (void)r;'),
]
FILE_CTX = [
 ('bound global',                  'c cpp', 'char gb[{E}];'),
 ('bound static global',           'c cpp', 'static char sb[{E}]; void* use_sb = sb;'),
 ('bound member, file struct',     'c cpp', 'struct S {{ char m[{E}]; }}; struct S gs;'),
 ('bound parameter, declaration',  'c cpp', 'void hp(char q[{E}]);'),
 ('bound parameter, definition',   'c cpp', 'void hp2(char q[{E}]) {{ (void)q; }}'),
 ('bound typedef, file',           'c cpp', 'typedef char TF[{E}]; TF tv;'),
 ('bound in cast, file',           'c cpp', 'void* vp = (char (*)[{E}])0;'),
 ('bit-field width, file struct',  'c cpp', 'struct B {{ unsigned b : {E}; }} bv;'),
 ('enumerator, file',              'c cpp', 'enum En {{ EB = {E} }}; enum En ev = EB;'),
 ('enumerator, file, class member','cpp',   'struct S {{ enum En {{ EB = {E} }} m; }}; S sv;'),
 ('initializer, global',           'c cpp', 'unsigned long gi = {E};'),
 ('initializer, static global',    'c cpp', 'static unsigned long si = {E}; unsigned long* use_si = &si;'),
 ('initializer, global aggregate', 'c cpp', 'unsigned long arr[] = {{ {E}, 2 }};'),
 ('initializer, constexpr global', 'c cpp', 'constexpr unsigned long cg = {E};'),
 ('static_assert, file',           'c cpp', 'static_assert({E} > 0, "");'),
 ('static_assert, file struct',    'c cpp', 'struct S {{ static_assert({E} > 0, ""); int q; }}; struct S sv;'),
 ('default argument',              'cpp',   'void d(unsigned long k = {E}); void use_d() {{ d(); }}'),
 ('template argument, file',       'cpp',   'W<{E}> wf;'),
 ('default template argument',     'cpp',   'template<unsigned long N = {E}> struct V {{}}; V<> v;'),
 ('contract requires, declaration','c cpp', 'void ct(int x, int* p, int a) CERASTES_REQUIRES({E} > 0);'),
 ('contract requires, definition', 'c cpp', 'void ct2(int x, int* p, int a) CERASTES_REQUIRES({E} > 0) {{ }}'),
 ('contract ensures, definition',  'c cpp', 'void ct3(int x, int* p, int a) CERASTES_ENSURES({E} > 0) {{ }}'),

 ('bound, struct in file sizeof',  'c',     'unsigned long gi = sizeof(struct {{ char m[{E}]; }});'),
 ('bound, parameter of file function-pointer type', 'c cpp', 'void (*fp)(char q[{E}]) = 0;'),
 ('type operand sizeof(char[E]) in file enum', 'c cpp', 'enum En {{ EB = sizeof(char[{E}]) }}; enum En ev = EB;'),
 ('designator index, global array', 'c',    'char gd[9] = {{ [({E}) % 9] = 1 }};'),
 ('default member initializer, file struct', 'cpp', 'struct S {{ unsigned long m = {E}; }}; S sv;'),
]
# typeof / decltype contexts; {O} = the bare operand (generic, or the C `?:` of type int / C++ prvalue)
TY_CTX = [
 ('declaration, local',        'fn',   'c cpp', '__typeof__({O}) v = 0; (void)v;'),
 ('declaration, static local', 'fn',   'c cpp', 'static __typeof__({O}) v; (void)v;'),
 ('typedef, local',            'fn',   'c cpp', 'typedef __typeof__({O}) T; T v = 0; (void)v;'),
 ('cast, local',               'fn',   'c cpp', 'long v = (__typeof__({O}))1; (void)v;'),
 ('pointer declarator, local', 'fn',   'c cpp', '__typeof__({O})* v = 0; (void)v;'),
 ('array element, local',      'fn',   'c cpp', '__typeof__({O}) v[2] = {{0, 0}}; (void)v;'),
 ('sizeof(typeof) local bound','fn',   'c cpp', 'char b[sizeof(__typeof__({O}))]; (void)b;'),
 ('sizeof(typeof) initializer','fn',   'c cpp', 'unsigned long z = sizeof(__typeof__({O})); (void)z;'),
 ('sizeof(typeof) static init','fn',   'c cpp', 'static unsigned long z = sizeof(__typeof__({O})); (void)z;'),
 ('member of local struct',    'fn',   'c cpp', 'struct L {{ __typeof__({O}) m; }}; struct L l; (void)l;'),
 ('malloc sizeof(typeof)',     'fn',   'c cpp', 'void* m = malloc(sizeof(__typeof__({O}))); (void)m;'),
 ('decltype declaration, local','fn',  'cpp',   'decltype({O}) v = 0; (void)v;'),
 ('decltype typedef, local',   'fn',   'cpp',   'using T = decltype({O}); T v = 0; (void)v;'),
 ('decltype cast, local',      'fn',   'cpp',   'long v = static_cast<decltype({O})>(1); (void)v;'),
 ('decltype sizeof, local bound','fn', 'cpp',   'char b[sizeof(decltype({O}))]; (void)b;'),
 ('typeof (C23 keyword), local','fn',  'c',     'typeof({O}) v = 0; (void)v;'),
 ('typeof_unqual, local',      'fn',   'c',     'typeof_unqual({O}) v = 0; (void)v;'),
 ('declaration, file',         'file', 'c cpp', '__typeof__({O}) gv;'),
 ('typedef, file',             'file', 'c cpp', 'typedef __typeof__({O}) TT; TT gv;'),
 ('cast in file initializer',  'file', 'c cpp', 'long gv = (__typeof__({O}))1;'),
 ('member of file struct',     'file', 'c cpp', 'struct S {{ __typeof__({O}) m; }}; struct S sv;'),
 ('parameter type',            'file', 'c cpp', 'void hp(__typeof__({O}) q) {{ (void)q; }}'),
 ('return type',               'file', 'c cpp', '__typeof__({O}) rt(void) {{ return 0; }}'),
 ('sizeof(typeof) global init','file', 'c cpp', 'unsigned long gi = sizeof(__typeof__({O}));'),
 ('sizeof(typeof) file bound', 'file', 'c cpp', 'char gb[sizeof(__typeof__({O}))];'),
 ('sizeof(typeof) static_assert','file','c cpp','static_assert(sizeof(__typeof__({O})) > 0, "");'),
 ('decltype declaration, file','file', 'cpp',   'decltype({O}) gv;'),
 ('decltype return type',      'file', 'cpp',   'auto rt(int g_x2) -> decltype({O}) {{ return 0; }}'),

 ('in local enumerator via sizeof(typeof)', 'fn', 'c cpp', 'enum L {{ A = sizeof(__typeof__({O})) }}; enum L e = A; (void)e;'),
 ('in local struct bound via sizeof(typeof)', 'fn', 'c cpp', 'struct L {{ char m[sizeof(__typeof__({O}))]; }}; struct L l; (void)l;'),
 ('in local bit-field via sizeof(typeof)', 'fn', 'c cpp', 'struct L {{ unsigned b : sizeof(__typeof__({O})); }}; struct L l; (void)l;'),
 ('in local struct static_assert via sizeof(typeof)', 'fn', 'c cpp', 'struct L {{ static_assert(sizeof(__typeof__({O})) > 0, ""); int q; }}; struct L l; (void)l;'),
 ('parameter of local prototype', 'fn', 'c cpp', 'void lp(__typeof__({O}) q);'),
 ('fixed enum underlying type, local', 'fn', 'c cpp', 'enum L : __typeof__({O}) {{ A }}; enum L e = A; (void)e;'),
 ('_Alignas(typeof), local', 'fn', 'c', '_Alignas(__typeof__({O})) char b; (void)b;'),
 ('template argument decltype, local', 'fn', 'cpp', 'WT<decltype({O})> w; (void)w;'),
]

def make(lang, scope, body):
    pre = C_GLOB
    if lang == 'cpp':
        pre += 'template<unsigned long N> struct W { };\ntemplate<class T> struct WT { };\n'
    if 'CERASTES_' in body:
        pre = '#include <cerastes.h>\n' + pre
    pre += 'void h(long);\n'
    if 'malloc(' in body:
        pre += 'extern "C" void* malloc(unsigned long);\n' if lang == 'cpp' else 'void* malloc(unsigned long);\n'
    if scope == 'fn':
        pre += 'void f(int x, int* p, int a) {\n    %s\n    (void)x; (void)p; (void)a;\n}\n' % body
    else:
        pre += body + '\n'
    return pre

jobs = []
for name, scope, langs, tmpl in [(n, s, l, t) for n, s, l, t in EXPR_CTX]:
    for lang in langs.split():
        for opname, (op, marker) in operands(lang, scope).items():
            for fn, E in (('sizeof', 'sizeof(%s)' % op), ('alignof', '__alignof__(%s)' % op)):
                jobs.append(('E', name, lang, opname, fn, marker, make(lang, scope, tmpl.format(E=E))))
for name, langs, tmpl in FILE_CTX:
    for lang in langs.split():
        ops = operands(lang, 'file')
        if name.startswith('contract'):
            ops = operands(lang, 'fn')
        for opname, (op, marker) in ops.items():
            for fn, E in (('sizeof', 'sizeof(%s)' % op), ('alignof', '__alignof__(%s)' % op)):
                jobs.append(('E', name, lang, opname, fn, marker, make(lang, 'file', tmpl.format(E=E))))
for name, scope, langs, tmpl in TY_CTX:
    for lang in langs.split():
        for opname, (op, marker) in operands(lang, scope).items():
            jobs.append(('T', name, lang, opname, 'typeof', marker, make(lang, scope, tmpl.format(O=op))))

os.makedirs(WORK + '/probes', exist_ok=True)
os.makedirs(WORK + '/il', exist_ok=True)

def one(i_job):
    i, (grp, name, lang, opname, fn, marker, src) = i_job
    stem = '%s%03d' % (grp, i)
    path = '%s/probes/%s.%s' % (WORK, stem, 'c' if lang == 'c' else 'cpp')
    open(path, 'w').write(src)
    rc, out = run_il(path, lang)
    open('%s/il/%s.il' % (WORK, stem), 'w').write(out)
    errs = [l for l in out.split('\n') if re.search(r'(^"[^"]+", line \d+[^:]*: error)|(^Command-line error)|catastrophic|Internal error|assertion failed', l)]
    marks, sizeofs, chains = analyse(out, marker) if rc == 0 else ([], [], [])
    return (stem, grp, name, lang, opname, fn, rc, errs[0] if errs else '', len(marks), sizeofs, chains)

from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(int(os.environ.get('JOBS', '6'))) as pool:
    res = list(pool.map(one, list(enumerate(jobs))))
with open(WORK + '/raw.tsv', 'w') as f:
    f.write('probe\tgroup\tcontext\tlang\toperand\tform\trc\terror\tmarks\tsizeof_nodes\tchains\n')
    for r in res:
        f.write('\t'.join([r[0], r[1], r[2], r[3], r[4], r[5], str(r[6]), r[7], str(r[8]), repr(r[9]), ' || '.join(r[10])]) + '\n')
print(len(res), 'probes')
