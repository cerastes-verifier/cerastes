#!/usr/bin/env python3
# audit C-f: the probe sources of item 1 (the set E: an element address for an UNNAMED pointer parameter of a callee with a quantified clause, and its neighbours), written into e/.
# Every file has `ok` and, on the next line, the wrong twin `bad` (the value compared is wrong): a form the tool accepts must verify `ok` and fail `bad` at its line only; a form it
# rejects is rejected in both.  The same file is run on the base binary (the main checkout's, aeffe16c) and on e2-j45: the two outcomes must agree.
import os
D = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'e')
NONNEG = 'CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }'
TAUT = 'CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }'
REQ = 'CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n))'
CALLEES = {
 # u: the unnamed parameter (no atom, not in the quantified clause)
 'mu': [NONNEG, 'CERASTES_PURE int mu(const int *a, const int *u, int n) ' + REQ + ' { return u == a ? a[0] : -1; }'],
 'mw': [NONNEG, 'CERASTES_PURE int mw(const int *a, const int *u, const int *w, int n) ' + REQ + ' { return u == w ? a[0] : -1; }'],
 # a row-pointer parameter, unnamed
 'mr': [NONNEG, 'CERASTES_PURE int mr(const int *a, int (*u)[3], int n) ' + REQ + ' { return u != 0 ? a[0] : -1; }'],
 # a structure-pointer parameter, unnamed
 'ms': [NONNEG, 'struct P { int x; int y; };', 'CERASTES_PURE int ms(const int *a, const struct P *u, int n) ' + REQ + ' { return u != 0 ? a[0] : -1; }'],
 # an int ** parameter, unnamed
 'mpp': [NONNEG, 'CERASTES_PURE int mpp(const int *a, int **u, int n) ' + REQ + ' { return u != 0 ? a[0] : -1; }'],
 # item 1(a): the quantified clause only in the ENSURES; `a` named by the atom
 'en': [TAUT, 'CERASTES_PURE int en(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return a[0]; }'],
 # the same with an unnamed `u`
 'eu': [TAUT, 'CERASTES_PURE int eu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(taut, a, n)) { return u == a ? a[0] : -1; }'],
 # the ensures' quantifier takes `u` as a trailing argument (a value); nothing in the requires names `u`
 'ec': ['CERASTES_PURE bool pe(int i, const int *a, const int *u, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0 || u == a; }',
        'CERASTES_PURE int ec(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_forall(pe, a, u, n)) { return u == a ? a[0] : -1; }'],
 # the requires' quantifier takes `u` as a trailing argument: `u` is NAMED
 'rq': ['CERASTES_PURE bool pe(int i, const int *a, const int *u, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0 || u == a; }',
        'CERASTES_PURE int rq(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(pe, a, u, n)) { return u == a ? a[0] : -1; }'],
 # control: no quantified clause at all
 'mv': ['CERASTES_PURE int mv(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return u == a ? a[0] : -1; }'],
}
A4 = 'int a[4] = {9, 1, 2, 3};'
M = 'int m[2][3] = {{1, 2, 3}, {4, 5, 6}};'
C3 = 'int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};'
C33 = 'int c[2][2][3] = {{{1, 2, 3}, {3, 4, 5}}, {{5, 6, 7}, {7, 8, 9}}};'
ST = 'struct T { int x; int m[2][3]; };'
SS = 'struct S { int x; int a[3]; };'
K = ('int k', 'CERASTES_REQUIRES(0 <= k && k < 2)')
K3 = ('int k', 'CERASTES_REQUIRES(0 <= k && k <= 2)')
RP = ('int r[][3]', 'CERASTES_REQUIRES(cerastes_reads_range(r, 2)) CERASTES_ENSURES(x, cerastes_reads_range(r, 2))')
RPK = ('int r[][3], int k', 'CERASTES_REQUIRES(cerastes_reads_range(r, 2) && 0 <= k && k < 2) CERASTES_ENSURES(x, cerastes_reads_range(r, 2))')
PS = ('struct T *ps', 'CERASTES_REQUIRES(cerastes_owns(*ps)) CERASTES_ENSURES(x, cerastes_owns(*ps))')
def write(name, desc, callee, top, hdr, decls, call, okv, badv, ret, pos='chk', main=False):
    lines = ['// audit C-f %s: %s' % (name, desc), '#include <cerastes.h>'] + CALLEES[callee] + list(top)
    params, contract = hdr if hdr else ('void', '')
    def body(v):
        if pos == 'chk':
            return '%s CERASTES_CHECK(%s == %s);' % (decls, call, v)
        if pos == 'inv':
            return '%s int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && %s == %s) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }' % (decls, call, v)
        if pos == 'once':
            return '%s CERASTES_INVARIANT(%s == %s) do { a[0] = a[0] + 0; } while (0);' % (decls, call, v)
        raise SystemExit(pos)
    if main:
        lines.append('int main(void) { %s return %s; }' % (body(okv), ret))
    else:
        lines.append('int ok(%s) %s { %s return %s; }' % (params, contract, body(okv), ret))
        lines.append('int bad(%s) %s { %s /*W L%d*/ return %s; }' % (params, contract, body(badv), len(lines) + 1, ret))
    with open(os.path.join(D, name + '.c'), 'w') as fh:
        fh.write('\n'.join(lines) + '\n')
def con(name, desc, callee, top, params, pre, ret='0', ens=''):
    # a contract position: the application in the `requires` of f (and optionally in its `ensures`)
    lines = ['// audit C-f %s: %s' % (name, desc), '#include <cerastes.h>'] + CALLEES[callee] + list(top)
    lines.append('int f(%s) CERASTES_REQUIRES(%s) CERASTES_ENSURES(x, cerastes_reads_range(p, n)%s) { (void)n; return %s; }' % (params, pre, ens, ret))
    with open(os.path.join(D, name + '.c'), 'w') as fh:
        fh.write('\n'.join(lines) + '\n')
AM = A4 + ' ' + M
RET = 'a[0] + m[0][0]'
# ---- 1(b): `const int *u`, the row forms and what could build the same node; a check ----
for name, desc, arg, decls, hdr, ret, top in [
 ('e01_row', 'm[1]', 'm[1]', AM, None, RET, []),
 ('e02_row_var', 'm[k], 0 <= k < 2', 'm[k]', AM, K, RET, []),
 ('e02b_row_var_past', 'm[k], 0 <= k <= 2: out of bounds expected in both functions', 'm[k]', AM, K3, RET, []),
 ('e03_row_paren', '(m[1])', '(m[1])', AM, None, RET, []),
 ('e04_amp_row_elem0', '&m[1][0]', '&m[1][0]', AM, None, RET, []),
 ('e05_amp_row0_elem0', '&m[0][0]', '&m[0][0]', AM, None, RET, []),
 ('e06_star_m', '*m', '*m', AM, None, RET, []),
 ('e07_star_m_plus', '*(m + 1)', '*(m + 1)', AM, None, RET, []),
 ('e08_amp_star_row', '&*m[1]', '&*m[1]', AM, None, RET, []),
 ('e09_row_plus0', 'm[1] + 0', 'm[1] + 0', AM, None, RET, []),
 ('e10_row_plus1', 'm[1] + 1', 'm[1] + 1', AM, None, RET, []),
 ('e11_amp_row_elem1', '&m[1][1]', '&m[1][1]', AM, None, RET, []),
 ('e12_cast_row', '(const int *)m[1]', '(const int *)m[1]', AM, None, RET, []),
 ('e13_cond_rows', 'k ? m[0] : m[1]', '(k ? m[0] : m[1])', AM, K, RET, []),
 ('e14_comma_row', '((void)0, m[1])', '((void)0, m[1])', AM, None, RET, []),
 ('e15_row3d', 'c[1][0] of int c[2][2][2]', 'c[1][0]', A4 + ' ' + C3, None, 'a[0] + c[0][0][0]', []),
 ('e16_row3d_var', 'c[1][k]', 'c[1][k]', A4 + ' ' + C3, K, 'a[0] + c[0][0][0]', []),
 ('e17_amp_3d_elem0', '&c[1][0][0]', '&c[1][0][0]', A4 + ' ' + C3, None, 'a[0] + c[0][0][0]', []),
 ('e18_star_3d', '*c[1]', '*c[1]', A4 + ' ' + C3, None, 'a[0] + c[0][0][0]', []),
 ('e19_row3d_var_outer', 'c[k][1]', 'c[k][1]', A4 + ' ' + C3, K, 'a[0] + c[0][0][0]', []),
 ('e20_static_row', 'sm[1] of a static local matrix', 'sm[1]', A4 + ' static int sm[2][3] = {{1, 2, 3}, {4, 5, 6}};', None, 'a[0] + sm[0][0]', []),
 ('e22_member_row', 's.m[1] of a matrix member', 's.m[1]', A4 + ' struct T s = {7, {{1, 2, 3}, {4, 5, 6}}};', None, 'a[0] + s.x', [ST]),
 ('e23_ptr_member_row', 'ps->m[1] through a parameter', 'ps->m[1]', A4, PS, 'a[0] + ps->x', [ST]),
 ('e24_rowparam_row', 'r[1] of a row parameter (code)', 'r[1]', A4, RP, 'a[0] + r[0][0]', []),
 ('e25_rowparam_row_var', 'r[k] of a row parameter', 'r[k]', A4, RPK, 'a[0] + r[0][0]', []),
 ('e26_rowparam_star', '*r of a row parameter', '*r', A4, RP, 'a[0] + r[0][0]', []),
 ('e27_elem_member_array', 'v[1].a: an array member of an element structure', 'v[1].a', A4 + ' struct S v[2] = {{7, {1, 2, 3}}, {8, {4, 5, 6}}};', None, 'a[0] + v[0].x', [SS]),
 ('e28_elem_member_row', 'v[1].m[0]: a row of a matrix member of an element structure', 'v[1].m[0]', A4 + ' struct T v[2] = {{7, {{1, 2, 3}, {4, 5, 6}}}, {8, {{1, 2, 3}, {4, 5, 6}}}};', None, 'a[0] + v[0].x', [ST]),
 ('e29_other_array', 'a second named array, bare', 'b', A4 + ' int b[3] = {1, 2, 3};', None, 'a[0] + b[0]', []),
 ('e30_ptr_var_row', 'a pointer variable set to m[1] (control)', 'q', AM + ' const int *q = m[1];', None, RET, []),
 ('e36_row_past', 'm[2]: one past the last row', 'm[2]', AM, None, RET, []),
 ('e37_row_neg', 'm[-1]', 'm[-1]', AM, None, RET, []),
 ('e38_rowptr_local', 'q[1] of a local pointer to rows', 'q[1]', AM + ' int (*q)[3] = m;', None, RET, []),
 ('e39_member_array', 's.a: an array member, bare', 's.a', A4 + ' struct S s = {7, {1, 2, 3}};', None, 'a[0] + s.x', [SS]),
 ('e40_nested_member_row', 'w.t.m[1]: a row of a matrix member of a member structure', 'w.t.m[1]', A4 + ' struct W w = {5, {7, {{1, 2, 3}, {4, 5, 6}}}};', None, 'a[0] + w.z', [ST, 'struct W { int z; struct T t; };']),
 ('e41_member_3d_row', 's.c[1][0]: a row of a three-dimensional member', 's.c[1][0]', A4 + ' struct U s = {7, {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}};', None, 'a[0] + s.x', ['struct U { int x; int c[2][2][2]; };']),
 ('e42_row_sub_expr', 'm[k - k]: the row index an expression', 'm[k - k]', AM, K, RET, []),
 ('e43_amp_row_var0', '&m[k][0]', '&m[k][0]', AM, K, RET, []),
]:
    write(name, desc, 'mu', top, hdr, decls, 'mu(a, %s, 3)' % arg, '-1', '9', ret)
# the global matrix in main: the verifying program is d12; its wrong twin
with open(os.path.join(D, 'e21_global_row_wrong.c'), 'w') as fh:
    fh.write('\n'.join(['// audit C-f e21: gm[1] of a global matrix in main, the wrong twin of d12; F L6', '#include <cerastes.h>'] + CALLEES['mu'] +
                       ['static int gm[2][3] = {{1, 2, 3}, {4, 5, 6}};', 'int main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, gm[1], 3) == 9); return 0; }']) + '\n')
with open(os.path.join(D, 'e21b_global_3d_row.c'), 'w') as fh:
    fh.write('\n'.join(['// audit C-f e21b: gc[1][0] of a three-dimensional global in main; V', '#include <cerastes.h>'] + CALLEES['mu'] +
                       ['static int gc[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}};', 'int main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, gc[1][0], 3) == -1); return 0; }']) + '\n')
# two unnamed parameters
write('e33_two_rows', 'two rows for two unnamed parameters (the same row: u == w)', 'mw', [], None, AM, 'mw(a, m[1], m[1], 3)', '9', '-1', RET)
write('e34_row_and_offset', 'a row and `b + 1` for two unnamed parameters: rejected', 'mw', [], None, AM + ' int b[3] = {1, 2, 3};', 'mw(a, m[1], b + 1, 3)', '-1', '9', RET + ' + b[0]')
write('e35_named_row_unnamed_row', 'a row for the NAMED parameter and one for the unnamed: rejected', 'mu', [], None, M, 'mu(m[0], m[1], 3)', '-1', '1', 'm[0][0]')
# ---- the same in a loop invariant and a do-once invariant ----
for name, desc, arg, decls, hdr, ret, top in [
 ('i01_row', 'm[1]', 'm[1]', AM, None, RET, []),
 ('i02_row_var', 'm[k]', 'm[k]', AM, K, RET, []),
 ('i03_row3d', 'c[1][0]', 'c[1][0]', A4 + ' ' + C3, None, 'a[0] + c[0][0][0]', []),
 ('i04_member_row', 's.m[1]', 's.m[1]', A4 + ' struct T s = {7, {{1, 2, 3}, {4, 5, 6}}};', None, 'a[0] + s.x', [ST]),
 ('i05_rowparam_row', 'r[1]', 'r[1]', A4, RP, 'a[0] + r[0][0]', []),
 ('i06_static_row', 'sm[1]', 'sm[1]', A4 + ' static int sm[2][3] = {{1, 2, 3}, {4, 5, 6}};', None, 'a[0] + sm[0][0]', []),
 ('i07_amp_row_elem0', '&m[1][0]', '&m[1][0]', AM, None, RET, []),
 ('i08_star_m', '*m', '*m', AM, None, RET, []),
 ('i09_ptr_member_row', 'ps->m[1]', 'ps->m[1]', A4, PS, 'a[0] + ps->x', [ST]),
 ('i10_elem_member_row', 'v[1].m[0]', 'v[1].m[0]', A4 + ' struct T v[2] = {{7, {{1, 2, 3}, {4, 5, 6}}}, {8, {{1, 2, 3}, {4, 5, 6}}}};', None, 'a[0] + v[0].x', [ST]),
]:
    write(name, desc + ' in a loop invariant', 'mu', top, hdr, decls, 'mu(a, %s, 3)' % arg, '-1', '9', ret, pos='inv')
write('o01_row_once', 'm[1] in a do-once invariant', 'mu', [], None, AM, 'mu(a, m[1], 3)', '-1', '9', RET, pos='once')
write('o02_row3d_once', 'c[1][0] in a do-once invariant', 'mu', [], None, A4 + ' ' + C3, 'mu(a, c[1][0], 3)', '-1', '9', 'a[0] + c[0][0][0]', pos='once')
# ---- contracts: every row decay is refused by the encoder there (as d08) ----
PRE = 'cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)'
con('c01_rowparam_con', 'r[1] of a row parameter in a requires', 'mu', [], 'const int *p, int r[][3], int n', PRE + ' && mu(p, r[1], n) == -1', 'r[0][0]')
con('c02_ptr_member_row_con', 'q->m[1] in a requires', 'mu', [ST], 'const int *p, struct T *q, int n', PRE + ' && cerastes_reads(*q) && mu(p, q->m[1], n) == -1', 'q->x')
con('c03_value_member_row_con', 't.m[1] of a by-value structure in a requires', 'mu', ['struct V { int x; int m[1][2]; };'], 'const int *p, struct V t, int n', PRE + ' && mu(p, t.m[0], n) == -1', 't.x')
con('c04_rowparam_star_con', '*r in a requires', 'mu', [], 'const int *p, int r[][3], int n', PRE + ' && mu(p, *r, n) == -1', 'r[0][0]')
con('c05_rowparam_amp_con', '&r[1][0] in a requires', 'mu', [], 'const int *p, int r[][3], int n', PRE + ' && mu(p, &r[1][0], n) == -1', 'r[0][0]')
con('c06_rowparam_ens', 'r[1] in an ensures', 'mu', [], 'const int *p, int r[][3], int n', PRE, 'r[0][0]', ' && mu(p, r[1], n) == -1')
con('c07_rowparam_var_con', 'r[n - 3] in a requires', 'mu', [], 'const int *p, int r[][3], int n', PRE + ' && n == 3 && mu(p, r[n - 3], n) == -1', 'r[0][0]')
# ---- a row-pointer parameter (unnamed) ----
for name, desc, arg, decls, hdr, ret in [
 ('t01_matrix_whole', 'm for int (*u)[3]', 'm', AM, None, RET),
 ('t02_amp_row0', '&m[0]', '&m[0]', AM, None, RET),
 ('t03_amp_row1', '&m[1]', '&m[1]', AM, None, RET),
 ('t04_matrix_plus', 'm + 1', 'm + 1', AM, None, RET),
 ('t05_3d_matrix', 'c[1] of int c[2][2][3]', 'c[1]', A4 + ' ' + C33, None, 'a[0] + c[0][0][0]'),
 ('t06_3d_matrix_var', 'c[k]', 'c[k]', A4 + ' ' + C33, K, 'a[0] + c[0][0][0]'),
 ('t07_amp_3d_row', '&c[1][0]', '&c[1][0]', A4 + ' ' + C33, None, 'a[0] + c[0][0][0]'),
 ('t08_rowparam_whole', 'the row parameter r forwarded', 'r', A4, RP, 'a[0] + r[0][0]'),
 ('t09_rowparam_amp', '&r[1]', '&r[1]', A4, RP, 'a[0] + r[0][0]'),
 ('t10_rowparam_plus', 'r + 1', 'r + 1', A4, RP, 'a[0] + r[0][0]'),
 ('t13_static_whole', 'a static local matrix whole', 'sm', A4 + ' static int sm[2][3] = {{1, 2, 3}, {4, 5, 6}};', None, 'a[0] + sm[0][0]'),
 ('t15_star_3d', '*c: the first matrix of a three-dimensional array', '*c', A4 + ' ' + C33, None, 'a[0] + c[0][0][0]'),
]:
    write(name, desc, 'mr', [], hdr, decls, 'mr(a, %s, 3)' % arg, '9', '-1', ret)
write('t14_member_whole', 's.m: a matrix member whole', 'mr', [ST], None, A4 + ' struct T s = {7, {{1, 2, 3}, {4, 5, 6}}};', 'mr(a, s.m, 3)', '9', '-1', 'a[0] + s.x')
write('t11_matrix_whole_inv', 'm for int (*u)[3] in a loop invariant', 'mr', [], None, AM, 'mr(a, m, 3)', '9', '-1', RET, pos='inv')
write('t12_3d_matrix_inv', 'c[1] in a loop invariant', 'mr', [], None, A4 + ' ' + C33, 'mr(a, c[1], 3)', '9', '-1', 'a[0] + c[0][0][0]', pos='inv')
con('t16_rowparam_whole_con', 'the row parameter forwarded in a requires', 'mr', [], 'const int *p, int r[][3], int n', PRE + ' && mr(p, r, n) == 9', 'r[0][0]')
con('t17_rowparam_amp_con', '&r[1] in a requires', 'mr', [], 'const int *p, int r[][3], int n', PRE + ' && mr(p, &r[1], n) == 9', 'r[0][0]')
# ---- a structure-pointer parameter (unnamed) ----
V2 = 'struct P v[2] = {{1, 2}, {3, 4}};'
for name, desc, arg, decls, ret, top in [
 ('s01_amp_struct', '&s', '&s', A4 + ' struct P s = {1, 2};', 'a[0] + s.x', []),
 ('s02_struct_array', 'v (an array of structures)', 'v', A4 + ' ' + V2, 'a[0] + v[0].x', []),
 ('s03_amp_elem', '&v[1]', '&v[1]', A4 + ' ' + V2, 'a[0] + v[0].x', []),
 ('s04_array_plus', 'v + 1', 'v + 1', A4 + ' ' + V2, 'a[0] + v[0].x', []),
 ('s05_amp_elem0', '&v[0]', '&v[0]', A4 + ' ' + V2, 'a[0] + v[0].x', []),
 ('s07_amp_member', '&w.p (a member structure)', '&w.p', A4 + ' struct W w = {5, {1, 2}};', 'a[0] + w.z', ['struct W { int z; struct P p; };']),
 ('s08_member_struct_array', 'w.ps (an array member of structures)', 'w.ps', A4 + ' struct Q w = {5, {{1, 2}, {3, 4}}};', 'a[0] + w.z', ['struct Q { int z; struct P ps[2]; };']),
 ('s09_member_struct_elem', '&w.ps[1]', '&w.ps[1]', A4 + ' struct Q w = {5, {{1, 2}, {3, 4}}};', 'a[0] + w.z', ['struct Q { int z; struct P ps[2]; };']),
]:
    write(name, desc, 'ms', top, None, decls, 'ms(a, %s, 3)' % arg, '9', '-1', ret)
con('s06a_struct_param_con', 'a structure-pointer parameter, bare, in a requires', 'ms', [], 'const int *p, const struct P *q, int n', PRE + ' && ms(p, q, n) == 9', '0')
con('s06b_struct_param_plus_con', 'q + 1 in a requires', 'ms', [], 'const int *p, const struct P *q, int n', PRE + ' && ms(p, q + 1, n) == 9', '0')
con('s06c_struct_param_amp_con', '&q[1] in a requires', 'ms', [], 'const int *p, const struct P *q, int n', PRE + ' && ms(p, &q[1], n) == 9', '0')
# ---- an int ** parameter (unnamed) ----
for name, desc, arg, decls, ret in [
 ('p01_ptr_array', 'pa (an array of pointers)', 'pa', A4 + ' int x = 1; int y = 2; int *pa[2] = {&x, &y};', 'a[0] + *pa[0]'),
 ('p02_ptr_matrix_row', 'pm[1] (a row of a matrix of pointers)', 'pm[1]', A4 + ' int x = 1; int y = 2; int *pm[2][2] = {{&x, &y}, {&y, &x}};', 'a[0] + *pm[0][0]'),
 ('p03_amp_ptr_elem', '&pa[1]', '&pa[1]', A4 + ' int x = 1; int y = 2; int *pa[2] = {&x, &y};', 'a[0] + *pa[0]'),
 ('p04_amp_ptr', '&q of a pointer local', '&q', A4 + ' int x = 1; int *q = &x;', 'a[0] + *q'),
]:
    write(name, desc, 'mpp', [], None, decls, 'mpp(a, %s, 3)' % arg, '9', '-1', ret)
# ---- item 1(a): callees whose quantified clause is only in the ensures ----
B3 = 'int b[3] = {1, 2, 3};'
write('a01_ens_named_bare', 'en(a, 3): the clause in the ensures, a bare array', 'en', [], None, A4, 'en(a, 3)', '9', '1', 'a[0]')
write('a02_ens_named_offset', 'en(a + 1, 2): named by the atom, an offset: rejected', 'en', [], None, A4, 'en(a + 1, 2)', '1', '9', 'a[0]')
write('a03_ens_named_row', 'en(m[1], 3): named by the atom, a row: rejected', 'en', [], None, M, 'en(m[1], 3)', '4', '1', 'm[0][0]')
write('a04_ens_unnamed_row', 'eu(a, m[1], 3): the clause in the ensures, a row for the unnamed parameter', 'eu', [], None, AM, 'eu(a, m[1], 3)', '-1', '9', RET)
write('a05_ens_unnamed_offset', 'eu(a, b + 1, 3): rejected', 'eu', [], None, A4 + ' ' + B3, 'eu(a, b + 1, 3)', '-1', '9', 'a[0] + b[0]')
write('a06_ens_unnamed_amp', 'eu(a, &b[1], 3): rejected', 'eu', [], None, A4 + ' ' + B3, 'eu(a, &b[1], 3)', '-1', '9', 'a[0] + b[0]')
write('a07_ens_trailing_row', 'ec(a, m[1], 3): the ensures quantifier takes u as a trailing argument; a row', 'ec', [], None, AM, 'ec(a, m[1], 3)', '-1', '9', RET)
write('a08_ens_trailing_offset', 'ec(a, b + 1, 3): rejected', 'ec', [], None, A4 + ' ' + B3, 'ec(a, b + 1, 3)', '-1', '9', 'a[0] + b[0]')
write('a09_req_trailing_row', 'rq(a, m[1], 3): the REQUIRES quantifier takes u as a trailing argument (named): rejected', 'rq', [], None, AM, 'rq(a, m[1], 3)', '-1', '9', RET)
write('a10_req_trailing_bare', 'rq(a, b, 3): a bare array for it', 'rq', [], None, A4 + ' ' + B3, 'rq(a, b, 3)', '-1', '9', 'a[0] + b[0]')
write('a11_ens_unnamed_row_inv', 'eu(a, m[1], 3) in a loop invariant', 'eu', [], None, AM, 'eu(a, m[1], 3)', '-1', '9', RET, pos='inv')
write('a12_ens_trailing_row_inv', 'ec(a, m[1], 3) in a loop invariant', 'ec', [], None, AM, 'ec(a, m[1], 3)', '-1', '9', RET, pos='inv')
write('a13_ens_named_offset_inv', 'en(a + 1, 2) in a loop invariant: rejected', 'en', [], None, A4, 'en(a + 1, 2)', '1', '9', 'a[0]', pos='inv')
con('a14_ens_named_offset_con', 'en(p + 1, n - 1) in a requires: rejected', 'en', [], 'const int *p, int n', 'cerastes_reads_range(p, n) && 3 <= n && en(p + 1, n - 1) >= 0', 'p[0]')
con('a15_ens_unnamed_offset_con', 'eu(p, p + 1, n) in a requires: rejected', 'eu', [], 'const int *p, int n', 'cerastes_reads_range(p, n) && 3 <= n && eu(p, p + 1, n) == -1', 'p[0]')
# ---- controls: no quantified clause ----
write('k01_noquant_row', 'mv(a, m[1], 3): no quantified clause', 'mv', [], None, AM, 'mv(a, m[1], 3)', '-1', '9', RET)
write('k02_noquant_offset', 'mv(a, b + 1, 3): no quantified clause, Part C accepts the offset', 'mv', [], None, A4 + ' ' + B3, 'mv(a, b + 1, 3)', '-1', '9', 'a[0] + b[0]')
print(len(os.listdir(D)), 'files')
