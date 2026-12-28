#!/usr/bin/env python3
"""Table 2: do the front end, gcc 16 and clang 21 agree on the TYPE (and size, alignment) of an operand?

usage: gen.py <outdir> <cerastes-fe> <repo-root> [--jobs N] [--only c|cpp]
Writes <outdir>/operands-{c,cpp}.tsv (id, section, text), src/*.c|cpp, raw-{c,cpp}.tsv (every operand: what each
of the three compilers says) and diff-{c,cpp}.tsv (only the operands on which they differ or one rejects).

Technique: each operand E gets one source line
    typedef __typeof__(E) Xi;  m0_i..mW_i = bit mask of the candidate types compatible with Xi;  sz_i = sizeof(E);  al_i = __alignof__(E)
(C++: plus ct_i, the value category).  gcc and clang: the values are read from the assembly (-S).  The front end:
from the initializer constants in --il_display.  A line that a compiler rejects is recorded and left out, and the
file is compiled again (up to 4 rounds)."""
import itertools
import json
import signal
import os
import random
import re
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor

OUT, FE, W = sys.argv[1], sys.argv[2], sys.argv[3]
JOBS = int(sys.argv[sys.argv.index('--jobs') + 1]) if '--jobs' in sys.argv else 6
ONLY = sys.argv[sys.argv.index('--only') + 1] if '--only' in sys.argv else None
rng = random.Random(20261227)
HANG_SECONDS = 150
HANG_RE = re.compile(r'\?.*\b(EBX|EMX|0x100000000) \+ "|\?.*"a" \+ (EBX|EMX)\b')

# ------------------------------------------------------------------ declarations
ENUMS = ['E_i', 'E_n', 'E_s', 'E_u8', 'E_ch', 'E_big', 'E_ubig', 'E_neg64']
ENUM_DECL = '''enum E_i { EI0, EI1 };
enum E_n { EN0 = -1, EN1 };
enum E_s : short { ES0, ES1 };
enum E_u8 : unsigned char { EU0, EU1 };
enum E_ch : char { EC0, EC1 };
enum E_big { EB0, EBX = 0x100000000 };
enum E_ubig { EW0, EWX = 0xFFFFFFFF };
enum E_neg64 { EM0 = -1, EMX = 0x100000000 };
'''
STRUCT_DECL = '''struct S {
    int m; char c[3]; const int k; volatile long v;
    int b1 : 1; unsigned ub1 : 1; int b3 : 3; unsigned ub3 : 3; int b16 : 16; int b31 : 31; unsigned ub31 : 31; int b32 : 32; unsigned ub32 : 32;
    long l33 : 33; unsigned long ul40 : 40; long long ll63 : 63; unsigned long long ull64 : 64; char bc : 4; signed char bsc : 7; unsigned char buc : 8; short bsh : 9; unsigned short bush : 16;
    _Bool bb : 1; enum E_i be : 3; enum E_s bes : 5; long bl8 : 8;
    int arr[2]; struct { int x; } n; union { int ux; float uf; }; const volatile short cvs;
};
union U { int i; double d; char c[5]; int ub : 7; };
struct T { double d; struct S s; };
struct A16 { _Alignas(16) char c; };
'''

# ------------------------------------------------------------------ variables
SCALARS_C = [('bool', '_Bool'), ('char', 'char'), ('schar', 'signed char'), ('uchar', 'unsigned char'), ('short', 'short'),
             ('ushort', 'unsigned short'), ('int', 'int'), ('uint', 'unsigned'), ('long', 'long'), ('ulong', 'unsigned long'),
             ('llong', 'long long'), ('ullong', 'unsigned long long'), ('i128', '__int128'), ('u128', 'unsigned __int128'),
             ('float', 'float'), ('double', 'double'), ('ldouble', 'long double')]
SCALARS_CPP = [('bool', 'bool')] + SCALARS_C[1:] + [('char8', 'char8_t'), ('char16', 'char16_t'), ('char32', 'char32_t'), ('wchar', 'wchar_t')]
CHAR_ALIASES_C = [('char8', '__CHAR8_TYPE__'), ('char16', '__CHAR16_TYPE__'), ('char32', '__CHAR32_TYPE__'), ('wchar', '__WCHAR_TYPE__')]
QUAL_VARS = [('cint', 'const int'), ('vint', 'volatile int'), ('cvint', 'const volatile int'), ('cchar', 'const char'),
             ('vshort', 'volatile short'), ('clong', 'const long'), ('cuint', 'const unsigned'), ('cdouble', 'const double'), ('vuchar', 'volatile unsigned char'),
             ('cshort', 'const short'), ('ce_s', 'const enum E_s'), ('ve_i', 'volatile enum E_i')]
PTR_VARS = [('pi', 'int*'), ('pci', 'const int*'), ('pvi', 'volatile int*'), ('pv', 'void*'), ('pcv', 'const void*'),
            ('pc', 'char*'), ('pcc', 'const char*'), ('ps', 'struct S*'), ('pcs', 'const struct S*'), ('ppi', 'int**'),
            ('pl', 'long*'), ('pd', 'double*'), ('pei', 'enum E_i*'), ('cpi', 'int* const'), ('vpi', 'int* volatile'),
            ('puc', 'unsigned char*'), ('pu', 'union U*'), ('pt', 'struct T*'), ('pbool', '_Bool*')]


TWINS = '''enum E_i2 { EI02, EI12 };
enum E_n2 { EN02 = -1, EN12 };
enum E_s2 : short { ES02, ES12 };
enum E_u82 : unsigned char { EU02, EU12 };
enum E_ch2 : char { EC02, EC12 };
enum E_big2 { EB02, EBX2 = 0x100000000 };
enum E_ubig2 { EW02, EWX2 = 0xFFFFFFFF };
enum E_neg642 { EM02 = -1, EMX2 = 0x100000000 };
'''


def decls(lang):
    sc = SCALARS_C if lang == 'c' else SCALARS_CPP
    enums = ENUM_DECL + (TWINS if lang == 'c' else '')
    struct = STRUCT_DECL
    if lang == 'cpp':
        enums += 'enum class EC { c0, c1 };\nenum class EC8 : unsigned char { d0, d1 };\n'
        struct = struct.replace('_Bool bb : 1', 'bool bb : 1').replace('_Alignas(16)', 'alignas(16)').replace('const int k;', 'int k;').replace('const volatile short cvs;', 'volatile short cvs;')
    out = [enums, struct]
    for n, t in sc:
        out.append('%s g_%s;' % (t, n))
    for n in ENUMS:
        out.append('enum %s g_%s;' % (n, n))
    if lang == 'cpp':
        out.append('EC g_EC; EC8 g_EC8;')
    for n, t in QUAL_VARS:
        out.append('%s g_%s%s;' % (t, n, ' = {}' if t.startswith('const') and lang == 'cpp' else ''))
    for n, t in PTR_VARS:
        t = t.replace('_Bool', 'bool') if lang == 'cpp' else t
        out.append('%s g_%s%s;' % (t, n, ' = 0' if t.endswith('const') and lang == 'cpp' else ''))
    out.append('''int (*g_pfn)(int); void (*g_pvfn)(void); int (*g_pa)[4]; const int (*g_pca)[4]; char (*g_pa3)[3];
int g_ai[4]; char g_ac[3]; const int g_cai[2] = {1, 2}; volatile int g_vai[4]; int g_a2[2][3]; struct S g_as[2]; short g_ash[5];
int g_fn(int); void g_vfn(void);
struct S g_s; struct T g_t; union U g_u; const struct S g_cs = {0}; volatile struct S g_vs; struct A16 g_a16;
_Alignas(32) int g_al32; _Alignas(16) char g_al16c[4];
int g_c;''' if lang == 'c' else '''int (*g_pfn)(int); void (*g_pvfn)(void); int (*g_pa)[4]; const int (*g_pca)[4]; char (*g_pa3)[3];
int g_ai[4]; char g_ac[3]; const int g_cai[2] = {1, 2}; volatile int g_vai[4]; int g_a2[2][3]; struct S g_as[2]; short g_ash[5];
int g_fn(int); void g_vfn(void);
struct S g_s; struct T g_t; union U g_u; const struct S g_cs = {0}; volatile struct S g_vs; struct A16 g_a16;
alignas(32) int g_al32; alignas(16) char g_al16c[4];
int g_c;''')
    out.append('const int k_zero = 0; const long k_lzero = 0; enum { Z_E = 0, Z_ONE = 1 };')
    if lang == 'cpp':
        out.append('constexpr int cx_zero = 0; constexpr long cx_lzero = 0; constexpr void* cx_pv = nullptr; constexpr int* cx_pi = nullptr;')
    return '\n'.join(out) + '\n'


# ------------------------------------------------------------------ candidate types
def candidates(lang):
    sc = [t for _, t in (SCALARS_C if lang == 'c' else SCALARS_CPP)]
    enums = ['enum ' + e for e in ENUMS]
    if lang == 'cpp':
        enums += ['EC', 'EC8']
    agg = ['struct S', 'union U', 'struct T', 'struct A16']
    nullptr_t = '__typeof__(nullptr)' if lang == 'c' else 'decltype(nullptr)'
    if lang == 'c':
        enums += ['enum %s2' % e for e in ENUMS]
    res = []
    for t in sc + enums + agg:
        for q in ('', 'const ', 'volatile ', 'const volatile '):
            res.append(q + t)
    res += ['void', nullptr_t]
    pointee = sc + ['void', 'const void', 'const int', 'volatile int', 'const volatile int', 'const char', 'const double', 'const long', 'struct S', 'const struct S', 'volatile struct S',
                    'union U', 'struct T', 'struct A16', 'int*', 'const int*', 'char*', 'const char*', 'void*', 'struct S*'] + ['enum ' + e for e in ENUMS]
    for t in pointee:
        res.append('%s*' % t)
    res += ['int* const*', 'int* volatile*', 'int (*)(int)', 'void (*)(void)', 'int (*)[4]', 'const int (*)[4]', 'char (*)[3]', 'int (**)(int)',
            'int* const', 'int* volatile', 'void* const', 'const int* const']
    res += ['int (int)', 'void (void)']
    arrays = []
    for elem in ['char', 'const char', 'signed char', 'unsigned char', 'const unsigned char']:
        for n in (1, 2, 3, 4, 5, 6, 7):
            arrays.append('%s[%d]' % (elem, n))
    for elem in (['__WCHAR_TYPE__', '__CHAR16_TYPE__', '__CHAR32_TYPE__'] if lang == 'c' else ['wchar_t', 'char16_t', 'char32_t', 'char8_t', 'const wchar_t', 'const char16_t', 'const char32_t', 'const char8_t']):
        for n in (2, 3, 4, 5):
            arrays.append('%s[%d]' % (elem, n))
    arrays += ['int[2]', 'int[4]', 'int[3]', 'const int[2]', 'const int[4]', 'volatile int[4]', 'int[2][3]', 'int[3]', 'struct S[2]', 'short[5]', 'int*[2]', 'const int[1]', 'int[1]', 'const struct S[2]', 'const short[5]', 'const char[2][3]']
    res += sorted(set(arrays))
    seen = []
    for r in res:
        if r not in seen:
            seen.append(r)
    return seen


# ------------------------------------------------------------------ operands
def operands(lang):
    """list of (section, text)."""
    cpp = lang == 'cpp'
    res = []
    add = lambda sec, e: res.append((sec, e))
    sc = SCALARS_C if not cpp else SCALARS_CPP
    svars = ['g_' + n for n, _ in sc]
    evars = ['g_' + n for n in ENUMS] + (['g_EC', 'g_EC8'] if cpp else [])
    ecst = ['EI1', 'EN0', 'ES1', 'EU1', 'EC1', 'EB0', 'EBX', 'EW0', 'EWX', 'EM0', 'EMX', 'Z_E'] + (['EC::c1', 'EC8::d1'] if cpp else [])
    qvars = ['g_' + n for n, _ in QUAL_VARS]
    bf = ['g_s.' + n for n in ['b1', 'ub1', 'b3', 'ub3', 'b16', 'b31', 'ub31', 'b32', 'ub32', 'l33', 'ul40', 'll63', 'ull64', 'bc', 'bsc', 'buc', 'bsh', 'bush', 'bb', 'be', 'bes', 'bl8']] + ['g_u.ub', 'g_cs.b3', 'g_vs.b3', 'g_ps->ub3']
    lits = ['0', '1', '1u', '1l', '1ul', '1ll', '1ull', '2147483647', '2147483648', '4294967295', '4294967296', '0x7fffffff', '0x80000000', '0xffffffff', '0x100000000',
            '0x7fffffffffffffff', '0xffffffffffffffff', '9223372036854775807', '18446744073709551615u', '017', '0b1', "1'000", '1z', '1uz', '1wb', '1uwb',
            '1.0', '1.0f', '1.0l', '1e1', '0x1p4', '1.0f16', '1.0f32', '1.0f64', '1.0f128', '1.0q', '1.0df', '1.0i',
            "'a'", "'\\xff'", "'ab'", "L'a'", "u'a'", "U'a'", "u8'a'", "'\\0'", "L'\\xffffffff'", "u'\\xffff'"]
    lits += ['true', 'false', 'nullptr', '__null']
    strs = ['"a"', '"abc"', '""', 'L"a"', 'u"a"', 'U"a"', 'u8"a"', '"a" "b"', 'u8"a" "b"', 'L"a" "b"', 'u"a" "b"', 'U"a" "b"', 'R"(a)"', 'LR"(a)"', 'u8R"(a)"', '"\\xff"', 'u"\\U0001F600"', 'L"\\U0001F600"', 'u8"\\u00e9"', '__func__']
    ptrs = ['g_' + n for n, _ in PTR_VARS] + ['g_pfn', 'g_pvfn', 'g_pa', 'g_pca', 'g_pa3']
    arrs = ['g_ai', 'g_ac', 'g_cai', 'g_vai', 'g_a2', 'g_as', 'g_ash', 'g_s.c', 'g_s.arr', 'g_cs.c', 'g_vs.arr', 'g_ps->c', 'g_u.c']
    fns = ['g_fn', 'g_vfn']
    aggs = ['g_s', 'g_t', 'g_u', 'g_cs', 'g_vs', 'g_a16', 'g_t.s', 'g_s.n', 'g_as[0]', '*g_ps', '*g_pcs', '*g_pu']

    prim = svars + evars + ecst + qvars + bf + lits + strs + ptrs + arrs + fns + aggs
    for e in prim:
        add('primary', e)
        add('parenthesized', '(%s)' % e)
    # alignment of the object against the type's
    for e in ['g_al32', 'g_al16c', '(g_al32)', 'g_al16c[0]', '*g_al16c', 'g_a16.c', 'g_a16', 'g_al32 + 0', '+g_al32', '(0, g_al32)', 'g_c ? g_al32 : g_al32', '(int)g_al32', '*&g_al32', '&g_al32', '(g_al32 = 1)', '++g_al32', 'g_al16c']:
        add('alignment', e)

    # unary
    arith = svars + evars + ['EI1', 'ES1', 'EBX', 'EWX', 'EMX'] + (['EC::c1'] if cpp else []) + qvars + bf
    for op in ['+', '-', '~', '!']:
        for e in arith + ['1', '1u', '1.0f', "'a'", "L'a'", "u'a'", "u8'a'", 'g_pi', 'g_ai', 'g_fn', 'g_s', '"a"', 'nullptr', 'true']:
            add('unary ' + op, '%s%s' % (op, e))
    for e in arith + ['g_pi', 'g_pv', 'g_ai', 'g_s']:
        add('unary ++/--', '++%s' % e)
        add('unary ++/--', '--%s' % e)
        add('unary ++/--', '%s++' % e)
        add('unary ++/--', '%s--' % e)
    for e in svars + evars + qvars + ptrs + arrs + fns + aggs + bf[:6] + strs[:6] + ['1', "'a'", '(1, g_int)', '++g_int', '(g_int = 1)', 'g_c ? g_int : g_int', '*g_pi', 'g_ai[0]', '-g_int']:
        add('address &', '&%s' % e)
    for e in ptrs + arrs + fns + strs[:9] + ['&g_int', '&g_cint', '&g_vint', '&g_s', '&g_cs', '&g_ai', '&g_fn', '(g_ai + 1)', '(g_pi + 0)', '(0, g_ai)', 'g_c ? g_ai : g_pi']:
        add('dereference *', '*%s' % e)
        add('dereference *', '**%s' % e)

    # casts
    cast_types = [t for _, t in sc] + ['enum ' + e for e in ENUMS] + ['const int', 'volatile int', 'const volatile long', 'void', 'int*', 'const int*', 'void*', 'int* const', 'struct S*', 'int (*)(int)', 'int (*)[4]', 'char*', 'union U', 'struct S', 'int[2]']
    if cpp:
        cast_types += ['EC', 'EC8', 'int&', 'const int&', 'int&&']
    for t in cast_types:
        for e in ['g_int', 'g_uchar', 'g_double', 'g_pi', 'g_s.b3', 'g_ai', '0', 'g_fn']:
            add('cast', '(%s)%s' % (t, e))
    if cpp:
        for t in ['int', 'long', 'unsigned', 'char8_t', 'wchar_t', 'EC']:
            add('cast', 'static_cast<%s>(g_int)' % t)
            add('cast', '%s(g_int)' % t.split()[0]) if ' ' not in t else None
            add('cast', '%s{1}' % t) if ' ' not in t else None
        for e in ['const_cast<int*>(g_pci)', 'reinterpret_cast<long>(g_pi)', 'reinterpret_cast<char*>(g_pi)', 'static_cast<void*>(g_pi)', 'static_cast<int&&>(g_int)', 'const_cast<const int&>(g_int)', 'reinterpret_cast<int&>(g_uint)', '__builtin_bit_cast(int, g_float)', 'int()', 'long{}', 'S{}', 'int{g_short}']:
            add('cast', e)

    # binary: full type x type over ARITH for the operators that the usual arithmetic conversions, shifts and ?: treat differently
    types = ['g_' + n for n, _ in sc] + ['g_' + n for n in ENUMS] + ['EI1', 'EBX', 'EWX', 'EMX', 'ES1', 'g_s.b1', 'g_s.ub1', 'g_s.b3', 'g_s.ub3', 'g_s.b16', 'g_s.b31', 'g_s.ub31', 'g_s.b32', 'g_s.ub32', 'g_s.l33', 'g_s.ul40', 'g_s.ll63', 'g_s.bc', 'g_s.bush', 'g_s.bb', 'g_s.be', 'g_cint', 'g_vshort']
    if cpp:
        types += ['g_EC']
    for a, b in itertools.product(types, types):
        add('binary +', '%s + %s' % (a, b))
        add('binary ?:', 'g_c ? %s : %s' % (a, b))
    for a, b in itertools.product(types, types[:24] + ['g_s.b3', 'g_s.ul40']):
        add('binary <<', '%s << %s' % (a, b))
    basic = ['g_' + n for n, _ in sc] + ['g_E_i', 'g_E_s', 'g_E_u8', 'g_E_big', 'g_s.b3', 'g_s.ub32', 'g_s.ul40']
    for a, b in itertools.product(basic, basic):
        add('binary ,', '(%s, %s)' % (a, b))
        add('assignment', '%s = %s' % (a, b))
    others = ['-', '*', '/', '%', '&', '|', '^', '>>', '==', '!=', '<', '>', '<=', '>=', '&&', '||']
    for op in others:
        for a in types:
            add('binary other', '%s %s %s' % (a, op, a))
        for _ in range(60):
            add('binary other', '%s %s %s' % (rng.choice(types), op, rng.choice(types)))
    for op in ['+=', '-=', '*=', '/=', '%=', '&=', '|=', '^=', '<<=', '>>=']:
        for a in ['g_bool', 'g_char', 'g_short', 'g_uint', 'g_long', 'g_double', 'g_E_i', 'g_s.b3', 'g_pi', 'g_vint']:
            for b in ['g_int', 'g_uchar', 'g_llong', 'g_float']:
                add('assignment', '%s %s %s' % (a, op, b))
    for a in ['g_int', 'g_cint', 'g_vint', 'g_pi', 'g_pv', 'g_s', 'g_u', 'g_ai[0]', 'g_s.m', 'g_ps->v', 'g_pfn', '*g_pa', 'g_s.arr']:
        for b in ['g_int', 'g_pi', '0', 'nullptr', 'g_s', 'g_u', 'g_fn', 'g_ai']:
            add('assignment', '%s = %s' % (a, b))

    # comparisons / logical with pointers
    pset = ['g_pi', 'g_pci', 'g_pv', 'g_ps', 'g_ai', 'g_pfn', 'g_fn', '"a"', 'nullptr', '0', '(void*)0', 'g_pa']
    for op in ['==', '!=', '<', '&&', '||']:
        for a, b in itertools.product(pset, pset):
            add('pointer compare', '%s %s %s' % (a, op, b))
    # pointer arithmetic
    idx = ['g_int', 'g_uint', 'g_long', 'g_char', 'g_bool', 'g_E_i', 'g_s.b3', '1', '1ull', 'g_i128', "'a'", 'g_E_s']
    for p in ['g_pi', 'g_pci', 'g_pv', 'g_ps', 'g_ai', 'g_cai', 'g_pa', 'g_pfn', '"abc"', 'L"abc"', 'u"abc"', 'u8"abc"', 'g_s.c', 'g_a2', 'g_as', 'g_vai', 'g_pvi', 'g_pc']:
        for i in idx:
            add('pointer + -', '%s + %s' % (p, i))
            add('pointer + -', '%s + %s' % (i, p))
            add('pointer + -', '%s - %s' % (p, i))
            add('subscript', '%s[%s]' % (p, i))
            add('subscript', '%s[%s]' % (i, p))
    for p, q in itertools.product(['g_pi', 'g_pci', 'g_ai', 'g_cai', 'g_pc', 'g_ac', '"a"', 'g_pv'], repeat=2):
        add('pointer - pointer', '%s - %s' % (p, q))
    for p in ['g_pa', 'g_pca', 'g_a2', 'g_pa3', 'g_ppi', 'g_as']:
        add('subscript', '%s[0]' % p)
        add('subscript', '%s[0][0]' % p)
        add('subscript', '0[%s]' % p)

    # members
    mem = ['m', 'c', 'k', 'v', 'b1', 'ub1', 'b3', 'b16', 'b32', 'ub32', 'l33', 'ul40', 'be', 'bb', 'arr', 'n', 'n.x', 'ux', 'uf', 'cvs', 'c[0]', 'arr[1]']
    for obj, sep in [('g_s', '.'), ('g_cs', '.'), ('g_vs', '.'), ('g_t.s', '.'), ('g_ps', '->'), ('g_pcs', '->'), ('(*g_ps)', '.'), ('g_as[0]', '.'), ('(&g_s)', '->'), ('(g_c ? g_s : g_s)', '.'), ('(g_s = g_s)', '.'), ('(0, g_s)', '.'), ('g_as', '->')]:
        for m in mem:
            add('member', '%s%s%s' % (obj, sep, m))
            if m in ('m', 'c', 'b3', 'ub32', 'ul40', 'arr'):
                add('member', '+%s%s%s' % (obj, sep, m))
                add('member', '&%s%s%s' % (obj, sep, m))

    # struct / array / function valued ?: and comma
    vals = ['g_s', 'g_cs', 'g_vs', 'g_u', 'g_ai', 'g_cai', 'g_ac', '"a"', '"abc"', 'g_fn', 'g_vfn', 'g_pfn', 'g_pi', 'g_pci', 'g_pvi', 'g_pv', 'g_pcv', 'g_ps', 'g_pcs', 'g_pa', 'g_pca', 'g_a2', 'g_cpi', 'g_vpi', 'g_ppi', 'nullptr', '0']
    for v in vals:
        add('comma non-arithmetic', '(0, %s)' % v)
        add('comma non-arithmetic', '(%s, 0)' % v)
    for a, b in itertools.product(vals, vals):
        add('?: non-arithmetic', 'g_c ? %s : %s' % (a, b))
    for a, b in itertools.product(vals[:14], vals[:14]):
        add('?: constant condition', '1 ? %s : %s' % (a, b))
        add('?: constant condition', '0 ? %s : %s' % (a, b))
    # GNU two-operand ?:
    for a, b in itertools.product(['g_int', 'g_s.b3', 'g_char', '1', '0', 'g_pi', 'g_ai', '"a"', 'g_s.ul40', 'g_E_s'], ['g_int', 'g_uint', 'g_long', 'g_double', 'g_pi', '0', 'g_s.ub3']):
        add('?: two-operand (GNU)', '%s ?: %s' % (a, b))

    # ------------------------------------------------ null pointer constants as arms of ?:
    npc = ['0', '0L', '0u', '0ull', "'\\0'", 'false', '(int)0', '(long)0', '(char)0', '(_Bool)0', '(short)0', '(int)0.0', '(int)0.5', '(int)(float)0', '(long)(double)0', 'Z_E', 'EI0', 'k_zero', 'k_lzero',
           'sizeof(g_int) - sizeof(g_int)', 'sizeof(int) * 0', '0 && g_c', '1 || g_c', '0 && 1', '!1', '1 == 0', '0 ? g_c : 0', '1 ? 0 : g_c', '1 ? 0 : 1', '(g_c, 0)', '((void)0, 0)', '(0, 0)', '1 - 1', '0 * 1', '0 * g_c', 'g_c * 0', 'g_c - g_c', '0 & g_c', '-0', '+0', '~-1', '(0)', '((0))',
           'nullptr', '__null', '__builtin_constant_p(g_c)', '__builtin_offsetof(struct S, m)', '__alignof__(int) - __alignof__(int)', '0 >> 1', '0 << 1', '0 / 1', '0 % 1', '0 + 0', '__LINE__ - __LINE__', '__extension__ 0', '__builtin_choose_expr(1, 0, g_c)', '_Generic(0, int: 0, default: 1)', 'sizeof(char[1]) - 1', '0x0', '00', "'a' - 'a'", '0LL', 'EI1 - EI1', 'EC0', '(E_i)0' if cpp else '(enum E_i)0']
    if cpp:
        npc += ['cx_zero', 'cx_lzero', 'int()', 'int{}', 'long{0}', 'static_cast<int>(0)', 'EC{}', 'cx_pv', 'cx_pi', 'decltype(nullptr)()']
    wrapped = ['(void*)0', '(void*)(0)', '((void*)0)', '(void*)0L', "(void*)'\\0'", '(void*)false', '(void*)(int)0', '(void*)(long)0', '(void*)(char)0', '(void*)(int)0.0', '(void*)(int)(float)0', '(void*)(1 - 1)', '(void*)(0 && g_c)', '(void*)(0 ? g_c : 0)', '(void*)((void)0, 0)', '(void*)(0, 0)', '(void*)(sizeof(g_int) - sizeof(g_int))', '(void*)Z_E', '(void*)EI0', '(void*)k_zero', '(void*)!1', '(void*)-0', '(void*)+0', '(void*)nullptr', '(void*)__null', '(void*)(_Bool)0', '(void*)__builtin_offsetof(struct S, m)',
               '(void*)(void*)0', '(void*)(int*)0', '(void*)(char*)0', '(void*)(long)(void*)0', '(const void*)0', '(volatile void*)0', '(void* const)0', '(const void* const)0', '(void*)(const int)0', '(void*)(volatile int)0',
               '(void*)1', '(void*)g_c', '(char*)0', '(int*)0', '(const int*)0', '(struct S*)0', '(int (*)(int))0', '(int**)0', '(void**)0', '(long*)0', '(void*)k_lzero', '(void*)(0 * g_c)', '(void*)(g_c - g_c)', '(void*)(1 == 0)', '(void*)(g_c, 0)', '(void*)(__extension__ 0)', '(void*)_Generic(0, int: 0, default: 1)']
    if cpp:
        wrapped += ['(void*)cx_zero', 'static_cast<void*>(0)', 'static_cast<void*>(nullptr)', 'reinterpret_cast<void*>(0)', 'static_cast<int*>(nullptr)', 'static_cast<void*>(__null)', 'cx_pv']
    other = ['g_pi', 'g_pci', 'g_ps', 'g_pfn', 'g_pc', 'g_ppi', 'g_pv', 'g_pa', 'g_ai', 'g_fn', '"a"']
    for x in npc + wrapped:
        for o in ['g_pi', 'g_pci', 'g_ps', 'g_pfn', 'g_pv']:
            add('null arm', 'g_c ? %s : %s' % (x, o))
            add('null arm', 'g_c ? %s : %s' % (o, x))
            add('null arm, condition 1', '1 ? %s : %s' % (x, o))
            add('null arm, condition 0', '0 ? %s : %s' % (o, x))
        for o in ['g_pc', 'g_ppi', 'g_pa', 'g_ai', 'g_fn', '"a"', '0', '(void*)0', 'nullptr']:
            add('null arm, other', '1 ? %s : %s' % (x, o))
    # the assignment/comparison/`==` forms use null-pointer constants too
    for x in npc + wrapped:
        add('null compare', 'g_pi == %s' % x)
        add('null assign', 'g_pi = %s' % x)

    # ------------------------------------------------ a sample of two levels
    a2 = types + ['g_pi', 'g_ai', 'g_ps', 'g_pv', '0', '1', "'a'", '1.0f', '"a"', 'nullptr']
    bops = ['+', '-', '*', '<<', '>>', '&', '|', '==', '<', '&&', ',', '=']
    uops = ['+', '-', '~', '!', '*', '&', '++']
    casts = ['(int)', '(unsigned char)', '(long)', '(short)', '(unsigned)', '(float)', '(_Bool)' if not cpp else '(bool)', '(enum E_s)', '(void*)', '(const int*)']

    def bin_(a, b):
        op = rng.choice(bops)
        if op == ',':
            return '(%s, %s)' % (a, b)
        if op == '=':
            return '(%s = %s)' % (a, b)
        return '(%s %s %s)' % (a, op, b)

    def node():
        a, b, c = rng.choice(a2), rng.choice(a2), rng.choice(a2)
        k = rng.randrange(8)
        if k == 0:
            return '%s + %s' % (bin_(a, b), c)
        if k == 1:
            return 'g_c ? %s : %s' % (bin_(a, b), c)
        if k == 2:
            return '%s%s' % (rng.choice(uops), bin_(a, b))
        if k == 3:
            return '%s%s' % (rng.choice(casts), bin_(a, b))
        if k == 4:
            return bin_(rng.choice(casts) + a, b)
        if k == 5:
            return bin_(rng.choice(uops) + '(' + a + ')', b)
        if k == 6:
            return '(g_c ? %s : %s) %s %s' % (a, b, rng.choice(['+', '-', '<<', '&', '==']), c)
        return bin_(bin_(a, b), c)

    for _ in range(9000):
        add('two levels', node())
    # two levels over bit-fields in full: gcc keeps a bit-field's width through some operators
    bfs = ['g_s.b1', 'g_s.ub1', 'g_s.b3', 'g_s.ub3', 'g_s.b31', 'g_s.ub31', 'g_s.b32', 'g_s.ub32', 'g_s.l33', 'g_s.ul40', 'g_s.ll63', 'g_s.bush', 'g_s.bb', 'g_s.be']
    for b in bfs:
        for tmpl in ['+%s', '-%s', '~%s', '!%s', '+(%s)', '%s + 0', '%s - 0', '%s * 1', '%s << 1', '%s >> 1', '%s & 1', '%s | 0', '1 + %s', '(0, %s)', '((0, %s), %s)', 'g_c ? %s : 0', 'g_c ? 0 : %s', 'g_c ? %s : %s', '1 ? %s : %s', '%s ?: 0', '(%s = 0)', '(%s += 1)', '++%s', '%s++', '--%s', '%s--', '(int)%s', '(g_c ? %s : 0) + 0', '-(0, %s)', '~(g_c ? %s : %s)', '(0, %s) + 0', '(%s = 0) + 0', '(%s++) + 0', '(g_c ? %s : %s) << 40', '(%s + %s) << 40', '(%s = 0) << 40', '(0, %s) << 40', '%s << 40', '(+%s) << 40', '(-%s) << 40', '%s + %s', '%s * %s', '-(%s + %s)', '%s == %s', '~%s + 1']:
            add('bit-field two levels', tmpl.replace('%s', b))
    out = []
    seen = set()
    for s, e in res:
        if e not in seen:
            seen.add(e)
            out.append((s, e))
    return out


# ------------------------------------------------------------------ source text
def preamble(lang, cands, drop):
    out = [decls(lang)]
    if lang == 'cpp':
        out.append('template<class T> struct RR { using t = T; }; template<class T> struct RR<T&> { using t = T; }; template<class T> struct RR<T&&> { using t = T; };')
    for i, t in enumerate(cands):
        out.append('typedef __typeof__(%s) C%d;' % (t, i) if i not in drop else 'struct D%d { int d; }; typedef struct D%d C%d;' % (i, i, i))
    return '\n'.join(out) + '\n'


def nwords(cands):
    return (len(cands) + 63) // 64


def line(lang, i, e, cands):
    parts = ['typedef __typeof__(%s) X%d;' % (e, i)]
    for w in range(nwords(cands)):
        terms = []
        for b, j in enumerate(range(w * 64, min(len(cands), w * 64 + 64))):
            if lang == 'c':
                terms.append('(__builtin_types_compatible_p(X%d*, C%d*) ? %dULL : 0)' % (i, j, 1 << b))
            else:
                terms.append('(__is_same(typename RR<X%d>::t, C%d) ? %dULL : 0)' % (i, j, 1 << b))
        parts.append('unsigned long long m%d_%d = %s;' % (w, i, ' | '.join(terms)))
    parts.append('unsigned long long sz_%d = sizeof(%s);' % (i, e))
    parts.append('unsigned long long al_%d = __alignof__(%s);' % (i, e))
    if lang == 'cpp':
        parts.append('unsigned long long ct_%d = (__is_same(decltype((%s)), typename RR<decltype((%s))>::t&) ? 1ULL : 0) + (__is_same(decltype((%s)), typename RR<decltype((%s))>::t&&) ? 2ULL : 0) + (__is_reference(X%d) ? 4ULL : 0);' % (i, e, e, e, e, i))
    return ' '.join(parts)


def names(lang, i, cands):
    ns = ['m%d_%d' % (w, i) for w in range(nwords(cands))] + ['sz_%d' % i, 'al_%d' % i]
    if lang == 'cpp':
        ns.append('ct_%d' % i)
    return ns


# ------------------------------------------------------------------ compilers
def build_env():
    env = dict(os.environ)
    txt = subprocess.run(['bash', '-c', '. %s/build/env.sh; env -0' % W], capture_output=True, text=True, check=True).stdout
    for l in txt.split('\0'):
        if '=' in l:
            k, v = l.split('=', 1)
            env[k] = v
    return env


ENV = build_env()


def compile_cmd(comp, lang, path):
    std = '-std=c23' if lang == 'c' else '-std=c++20'
    if comp == 'gcc':
        return ['nice', '-n', '10', 'gcc-16' if lang == 'c' else 'g++-16', std, '-S', '-o', '-', path]
    if comp == 'clang':
        return ['nice', '-n', '10', 'clang-21' if lang == 'c' else 'clang++-21', std, '-ferror-limit=0', '-S', '-o', '-', path]
    inc = ENV['EDG_CLANG_CINCL_SCRAPE' if lang == 'c' else 'EDG_CLANG_INCL_SCRAPE']
    a = ['nice', '-n', '10', FE, '--clang_version=' + ENV['EDG_CLANG_VER_SCRAPE']]
    a += ['--sys_include=' + d for d in inc.split(':') if d]
    a += ['--sys_include=' + W + '/include', '--c23' if lang == 'c' else '--c++20', '--error_limit=1000000', '--no_wrap_diagnostics', '--il_display', path]
    return a


ERR = {'gcc': re.compile(r'^[^:\n]+\.(?:c|cpp):(\d+):\d+: (?:fatal )?error:', re.M), 'clang': re.compile(r'^[^:\n]+\.(?:c|cpp):(\d+):\d+: (?:fatal )?error:', re.M),
       'fe': re.compile(r'"[^"\n]+", line (\d+)[^:\n]*:\s*(?:error|catastrophic error)', re.M)}


def values_asm(text):
    res = {}
    cur = None
    for l in text.split('\n'):
        m = re.match(r'^([A-Za-z_]\w*):', l)
        if m:
            cur = m.group(1)
            continue
        if cur:
            m = re.match(r'^\s+\.quad\s+(-?\d+)', l)
            if m:
                res[cur] = int(m.group(1)) % (1 << 64)
                cur = None
                continue
            m = re.match(r'^\s+\.zero\s+8\b', l)
            if m:
                res[cur] = 0
                cur = None
    return res


# the front end's --il_display is large: awk keeps the name and the initializer constant of each file-scope variable
AWK = '/^file-scope variable@/{f=1;next} /^$/{f=0} f && /  name:/{print "N",$NF} f && /^constant:/{print "C",$NF}'


def run_cmd(comp, cmd):
    if comp == 'fe':
        cmd = ['bash', '-c', 'set -o pipefail; "$@" | nice -n 10 awk \'%s\'' % AWK, 'x'] + cmd
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True, errors='replace', env=ENV, start_new_session=True)
    try:
        out, err = p.communicate(timeout=HANG_SECONDS)
    except subprocess.TimeoutExpired:
        os.killpg(p.pid, signal.SIGKILL)
        p.communicate()
        raise
    return subprocess.CompletedProcess(cmd, p.returncode, out, err)


def values_il(text):
    res = {}
    name = None
    for l in text.split('\n'):
        if l.startswith('N '):
            m = re.match(r'N "((?:m\d+|sz|al|ct)_\d+)"', l)
            name = m.group(1) if m else None
        elif l.startswith('C ') and name:
            m = re.match(r'C (-?\d+)', l)
            if m:
                res[name] = int(m.group(1)) % (1 << 64)
            name = None
    return res


def values_il_old(text):
    res = {}
    cur = None
    for block in re.split(r'\n\n+', text):
        if not block.startswith('file-scope variable@'):
            continue
        n = re.search(r'name:\s+file-scope id-name@[0-9a-f]+: "((?:m\d+|sz|al|ct)_\d+)"', block)
        if not n:
            continue
        c = re.search(r'\nconstant:\s+file-scope constant@[0-9a-f]+: (-?\d+)', block)
        if c:
            res[n.group(1)] = int(c.group(1)) % (1 << 64)
        else:
            res[n.group(1)] = None
    return res


def run_one(comp, lang, stem, head, body, cands):
    """body: list of (operand id, source line).  returns {id: tuple | 'REJECT: msg' | 'NOVALUE'}."""
    ext = 'c' if lang == 'c' else 'cpp'
    res = {}
    live = list(body)
    for rnd in range(120):
        path = '%s/src/%s.%s.%d.%s' % (OUT, stem, comp, rnd, ext)
        src = head + ''.join(l + '\n' for _, l in live)
        open(path, 'w').write(src)
        first = head.count('\n') + 1
        try:
            p = run_cmd(comp, compile_cmd(comp, lang, path))
        except subprocess.TimeoutExpired:
            os.unlink(path)
            if len(live) == 1:
                res[live[0][0]] = 'HANG: no answer in %d s' % HANG_SECONDS
                return res
            half = len(live) // 2
            res.update(run_one(comp, lang, stem + 'a', head, live[:half], cands))
            res.update(run_one(comp, lang, stem + 'b', head, live[half:], cands))
            return res
        out = p.stdout + p.stderr
        diag = p.stderr
        bad = {}
        for m in ERR[comp].finditer(diag):
            ln = int(m.group(1))
            msg = diag[m.start():m.start() + 1500].split('\n')
            text = msg[0].split('error:', 1)[1].strip() if 'error:' in msg[0] else ''
            if comp == 'fe' and not text and len(msg) > 1:
                text = msg[1].strip()
            if ln < first:
                continue  # an error reported at a declaration on behalf of a body line: the bisection finds that line
            bad.setdefault(ln - first, text[:160])
        if bad:
            for k, t in bad.items():
                res[live[k][0]] = 'REJECT: ' + t
            live = [x for k, x in enumerate(live) if k not in bad]
            os.unlink(path)
            continue
        if p.returncode != 0:
            if len(live) == 1:
                res[live[0][0]] = 'CRASH: rc=%d %s' % (p.returncode, out.strip().split('\n')[-1][:160])
                return res
            os.unlink(path)
            half = len(live) // 2
            res.update(run_one(comp, lang, stem + 'a', head, live[:half], cands))
            res.update(run_one(comp, lang, stem + 'b', head, live[half:], cands))
            return res
        vals = values_asm(p.stdout) if comp != 'fe' else values_il(p.stdout)
        for i, _ in live:
            got = [vals.get(n) for n in names(lang, i, cands)]
            res[i] = tuple(got) if None not in got else 'NOVALUE'
        os.unlink(path)
        return res
    for i, _ in live:
        res[i] = 'REJECT: (still errors after 120 rounds)'
    return res


def normalise_enums(types):
    """C: __builtin_types_compatible_p says an enumeration is compatible with its integer type.  A type that
    matches both twins of an enumeration is that integer type; one that matches one twin is the enumeration."""
    def base(t):
        return t.replace('const ', '').replace('volatile ', '')
    names = {base(t) for t in types}
    both = {e for e in ENUMS if 'enum ' + e in names and 'enum %s2' % e in names}
    one = {e for e in ENUMS if ('enum ' + e in names) != ('enum %s2' % e in names)}
    if one:
        keep = one
        return [t for t in types if base(t) in {'enum ' + e for e in keep} | {'enum %s2' % e for e in keep}]
    return [t for t in types if not base(t).startswith('enum ')]


def describe(lang, cands, v):
    if isinstance(v, str) or v is None:
        return v
    nw = nwords(cands)
    types = []
    for w in range(nw):
        for b in range(64):
            if v[w] >> b & 1:
                types.append(cands[w * 64 + b])
    if lang == 'c':
        types = normalise_enums(types)
    s = '{%s} size=%d align=%d' % ('; '.join(types) if types else 'OTHER (no candidate type)', v[nw], v[nw + 1])
    if lang == 'cpp':
        c = v[nw + 2]
        s += ' ' + {0: 'prvalue', 1: 'lvalue', 2: 'xvalue'}[c & 3] + (' typeof-is-reference' if c & 4 else '')
    return s


# ------------------------------------------------------------------ main
os.makedirs(OUT + '/src', exist_ok=True)
os.makedirs(OUT + '/cache', exist_ok=True)
for lang in ('c', 'cpp'):
    if ONLY and lang != ONLY:
        continue
    cands = candidates(lang)
    ops = operands(lang)
    with open('%s/operands-%s.tsv' % (OUT, lang), 'w') as f:
        for i, (s, e) in enumerate(ops):
            f.write('%d\t%s\t%s\n' % (i, s, e))
    # candidate types that any of the three rejects are replaced by a type nothing has
    drop = set()
    for comp in ('gcc', 'clang', 'fe'):
        for _ in range(5):
            head = preamble(lang, cands, drop)
            path = '%s/src/cands.%s.%s' % (OUT, comp, 'c' if lang == 'c' else 'cpp')
            open(path, 'w').write(head)
            p = subprocess.run(compile_cmd(comp, lang, path), capture_output=True, text=True, errors='replace', env=ENV, timeout=600)
            diag = p.stderr if comp != 'fe' else p.stdout + p.stderr
            bad = [int(m.group(1)) for m in ERR[comp].finditer(diag)]
            if not bad:
                if p.returncode != 0:
                    raise RuntimeError(comp + ' fails on the preamble\n' + diag[-3000:])
                break
            lines = head.split('\n')
            for ln in bad:
                m = re.match(r'typedef __typeof__\(.*\) C(\d+);$', lines[ln - 1])
                if not m:
                    raise RuntimeError('%s: preamble line %d rejected: %s\n%s' % (comp, ln, lines[ln - 1], diag[:2000]))
                drop.add(int(m.group(1)))
                print(lang, comp, 'rejects candidate type', cands[int(m.group(1))])
    head = preamble(lang, cands, drop)
    size = 250
    chunks = [[(i, line(lang, i, ops[i][1], cands)) for i in range(a, min(a + size, len(ops)))] for a in range(0, len(ops), size)]
    print(lang, len(ops), 'operands,', len(cands), 'candidate types,', len(chunks), 'files', flush=True)
    results = {}
    tasks = [(comp, k) for k in range(len(chunks)) for comp in ('gcc', 'clang', 'fe')]

    def go(t):
        comp, k = t
        cache = '%s/cache/%s-%s%03d.json' % (OUT, comp, lang, k)
        if os.path.exists(cache):
            return comp, {int(i): (tuple(v) if isinstance(v, list) else v) for i, v in json.load(open(cache)).items()}
        todo = chunks[k]
        hung = []
        if comp == 'fe':
            # an enumerator beyond 32 bits added to a string literal makes the front end loop in an error path (found by bisection)
            hung = [i for i, _ in todo if HANG_RE.search(ops[i][1])]
            todo = [x for x in todo if x[0] not in hung]
        r = run_one(comp, lang, '%s%03d' % (lang, k), head, todo, cands)
        for i in hung:
            r[i] = 'HANG: the front end does not answer (0x100000000 + a string literal under ?:)'
        json.dump(r, open(cache, 'w'))
        return comp, r

    with ThreadPoolExecutor(JOBS) as pool:
        for n, (comp, r) in enumerate(pool.map(go, tasks)):
            for i, v in r.items():
                results.setdefault(i, {})[comp] = v
            if n % 30 == 0:
                print(lang, 'done', n + 1, '/', len(tasks), flush=True)
    raw = open('%s/raw-%s.tsv' % (OUT, lang), 'w')
    dif = open('%s/diff-%s.tsv' % (OUT, lang), 'w')
    hdr = 'id\tsection\toperand\tfront end\tgcc 16\tclang 21\n'
    raw.write(hdr)
    dif.write(hdr)
    counts = {'agree': 0, 'all reject': 0, 'differ': 0}
    for i, (s, e) in enumerate(ops):
        r = results.get(i, {})
        d = [describe(lang, cands, r.get(c, 'MISSING')) for c in ('fe', 'gcc', 'clang')]
        row = '%d\t%s\t%s\t%s\n' % (i, s, e, '\t'.join(d))
        raw.write(row)
        rej = [x.startswith('REJECT') for x in d]
        if any(x.startswith('HANG') for x in d):
            counts.setdefault('hang', 0)
            counts['hang'] += 1
            dif.write(row)
        elif all(rej):
            counts['all reject'] += 1
        elif d[0] == d[1] == d[2]:
            counts['agree'] += 1
        else:
            counts['differ'] += 1
            dif.write(row)
    print(lang, counts, flush=True)
