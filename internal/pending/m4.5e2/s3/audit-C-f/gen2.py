#!/usr/bin/env python3
# audit C-f, second set: (e2/) spellings of a plain ARRAY's decay for the unnamed parameter that could reach the predicate as an ElemAddr(array, 0) which is no row (the base's outcome decides),
# and (z/) item 3's other route: a `pure` g WITHOUT a quantified clause whose REQUIRES applies a callee h WITH one to g's own parameters; g applied at an offset and to a row
import os
H = os.path.dirname(os.path.abspath(__file__))
exec(open(os.path.join(H, 'gen.py')).read().split('AM = A4')[0].replace("D = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'e')", "D = os.path.join(H, 'e2')"))
B3 = 'int b[3] = {1, 2, 3};'
M = 'int m[2][3] = {{1, 2, 3}, {4, 5, 6}};'
for name, desc, arg, decls, ret in [
 ('f01_array_cast', '(const int *)b', '(const int *)b', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f02_array_cast_nonconst', '(int *)b', '(int *)b', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f03_array_comma', '((void)0, b)', '((void)0, b)', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f04_array_amp_star', '&*b', '&*b', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f05_array_star_amp', '*&b', '*&b', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f06_row_star_amp', '*&m[1]', '*&m[1]', A4 + ' ' + M, 'a[0] + m[0][0]'),
 ('f07_array_paren', '(b)', '(b)', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f08_array_cond', '(k ? b : b)', '(a[1] ? b : b)', A4 + ' ' + B3, 'a[0] + b[0]'),
 ('f09_row_cast_nonconst', '(int *)m[1]', '(int *)m[1]', A4 + ' ' + M, 'a[0] + m[0][0]'),
 ('f10_static_array', 'a static local array, bare', 'sb', A4 + ' static int sb[3] = {1, 2, 3};', 'a[0] + sb[0]'),
 ('f11_array_same', 'the same array for both parameters', 'a', A4, 'a[0]'),
]:
    write(name, desc, 'mu', [], None, decls, 'mu(a, %s, 3)' % arg, '9' if name == 'f11_array_same' else '-1', '-1' if name == 'f11_array_same' else '9', ret)
write('f20_array_cast_inv', '(const int *)b in a loop invariant', 'mu', [], None, A4 + ' ' + B3, 'mu(a, (const int *)b, 3)', '-1', '9', 'a[0] + b[0]', pos='inv')
write('f21_array_bare_inv', 'b in a loop invariant', 'mu', [], None, A4 + ' ' + B3, 'mu(a, b, 3)', '-1', '9', 'a[0] + b[0]', pos='inv')
with open(os.path.join(H, 'e2', 'f12_compound_literal.c'), 'w') as fh:
    fh.write('\n'.join(['// audit C-f f12: a compound literal array for the unnamed parameter (C only)', '#include <cerastes.h>'] + CALLEES['mu'] +
      ['int ok(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, (int[3]){1, 2, 3}, 3) == -1); return a[0]; }']) + '\n')
# ---- z: g's REQUIRES applies h (h's clause is a tautology, so g's requires is well formed without g stating a quantifier) ----
Z = os.path.join(H, 'z')
TAUT = 'CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }'
HQ = 'CERASTES_PURE int hq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(taut, a, n)) { return a[0]; }'
GQ = 'CERASTES_PURE int gq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hq(a, n) >= 5) { return a[0]; }'
# F2 shape (round C-d): the second pointer read unindexed inside the clause
T2 = 'CERASTES_PURE bool taut_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0] || a[i] < b[0]; }'
H2 = 'CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(taut_b0, a, b, n)) { return a[0]; }'
G2 = 'CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && hh(a, b, n) >= 5) { return a[0]; }'
# F1 shape: a pointer used as a value inside another pointer's index
T1 = 'CERASTES_PURE bool taut_idx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b] || a[i] < b[a == b]; }'
H1 = 'CERASTES_PURE int hi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(taut_idx, a, b, n)) { return a[0]; }'
G1 = 'CERASTES_PURE int gi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && hi(a, b, n) >= 5) { return a[0]; }'
# g with an unnamed u whose requires applies a callee hu to u that has a quantified clause over ITS other parameter
def zw(name, desc, pre, fns):
    lines = ['// audit C-f %s: %s' % (name, desc), '#include <cerastes.h>'] + pre
    for k, f in enumerate(fns):
        lines.append(f.replace('@L', 'L%d' % (len(lines) + 1)))
    with open(os.path.join(Z, name + '.c'), 'w') as fh:
        fh.write('\n'.join(lines) + '\n')
A5 = 'int a[4] = {9, 5, 6, 7};'
A5w = 'int a[4] = {9, 4, 6, 7};'
zw('z01_req_apply_check', 'gq(a + 1, 3) in a check; g requires hq(a, n) >= 5 (h has the clause); expected: F L7 L8 only', [TAUT, HQ, GQ], [
 'int ok(void) { %s CERASTES_CHECK(gq(a + 1, 3) == 5); return a[0]; }' % A5,
 'int bad1(void) { %s CERASTES_CHECK(gq(a + 1, 3) == 9); /*W @L*/ return a[0]; }' % A5,
 'int bad2(void) { %s CERASTES_CHECK(gq(a + 1, 3) == 4); /*W @L: the requires of gq fails (a[1] is 4)*/ return a[0]; }' % A5w])
zw('z02_req_apply_inv', 'the same in a loop invariant; expected: F L7 L8 only', [TAUT, HQ, GQ], [
 'int ok(void) { %s int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gq(a + 1, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }' % A5,
 'int bad1(void) { %s int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gq(a + 1, 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W @L*/ return a[0]; }' % A5,
 'int bad2(void) { %s int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gq(a + 1, 3) == 4) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W @L*/ return a[0]; }' % A5w])
zw('z03_req_apply_con', 'the same in a contract, with callers; expected: F L7 L9 L10 only', [TAUT, HQ, GQ], [
 'int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && gq(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == gq(p + 1, n - 1)) { (void)n; return p[1]; }',
 'int bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && gq(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == gq(p + 1, n - 1)) { (void)n; return p[0]; /*W @L*/ }',
 'int c_ok(void) { %s int r = ok(a, 4); CERASTES_CHECK(r == 5); return r; }' % A5,
 'int c_bad1(void) { %s int r = ok(a, 4); /*W @L: precondition (a[1] is 4)*/ return r; }' % A5w,
 'int c_bad2(void) { %s int r = ok(a, 4); CERASTES_CHECK(r == 9); /*W @L*/ return r; }' % A5])
zw('z04_req_apply_f2_check', 'F2-shaped clause in h; gg(a + 1, b, 3) in a check; expected: F L7 L8 only', [T2, H2, G2], [
 'int ok(void) { %s int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 5); return a[0] + b[0]; }' % A5,
 'int bad1(void) { %s int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 9); /*W @L*/ return a[0] + b[0]; }' % A5,
 'int bad2(void) { %s int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 4); /*W @L*/ return a[0] + b[0]; }' % A5w])
zw('z05_req_apply_f2_b_check', 'F2-shaped clause; the offset on the unindexed pointer: gg(a, b + 1, 3); expected: F L7 only', [T2, H2, G2], [
 'int ok(void) { int a[3] = {5, 6, 7}; int b[4] = {9, 5, 0, 0}; CERASTES_CHECK(gg(a, b + 1, 3) == 5); return a[0] + b[0]; }',
 'int bad1(void) { int a[3] = {5, 6, 7}; int b[4] = {9, 5, 0, 0}; CERASTES_CHECK(gg(a, b + 1, 3) == 9); /*W @L*/ return a[0] + b[0]; }'])
zw('z06_req_apply_f1_check', 'F1-shaped clause in h; gi(a + 1, b, 3) in a check; expected: F L7 only', [T1, H1, G1], [
 'int ok(void) { %s int b[2] = {5, 5}; CERASTES_CHECK(gi(a + 1, b, 3) == 5); return a[0] + b[0]; }' % A5,
 'int bad1(void) { %s int b[2] = {5, 5}; CERASTES_CHECK(gi(a + 1, b, 3) == 9); /*W @L*/ return a[0] + b[0]; }' % A5])
zw('z07_req_apply_f1_inv', 'F1-shaped clause; a loop invariant; expected: F L7 only', [T1, H1, G1], [
 'int ok(void) { %s int b[2] = {5, 5}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gi(a + 1, b, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + b[0]; }' % A5,
 'int bad1(void) { %s int b[2] = {5, 5}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gi(a + 1, b, 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } /*W @L*/ return a[0] + b[0]; }' % A5])
zw('z08_req_apply_f2_con', 'F2-shaped clause; a contract with callers; expected: F L7 L9 only', [T2, H2, G2], [
 'int ok(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && gg(p + 1, q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[1]; }',
 'int bad(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && gg(p + 1, q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[0]; /*W @L*/ }',
 'int c_ok(void) { %s int b[4] = {5, 0, 0, 0}; int r = ok(a, b, 4); CERASTES_CHECK(r == 5); return r; }' % A5,
 'int c_bad(void) { %s int b[4] = {5, 0, 0, 0}; int r = ok(a, b, 4); /*W @L*/ return r; }' % A5w])
# the same route without any offset (the control: must agree with the base binary)
zw('z09_req_apply_bare_check', 'control: gq(a, 3) bare; expected: F L7 only', [TAUT, HQ, GQ], [
 'int ok(void) { int a[3] = {5, 6, 7}; CERASTES_CHECK(gq(a, 3) == 5); return a[0]; }',
 'int bad1(void) { int a[3] = {5, 6, 7}; CERASTES_CHECK(gq(a, 3) == 9); /*W @L*/ return a[0]; }'])
# an unnamed u of g, whose requires applies hu(u-free...) : g's unnamed parameter given a row while g's requires applies a quantified callee to the OTHER parameter
GU = 'CERASTES_PURE int gu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hq(a, n) >= 5) { return u == a ? a[0] : -1; }'
zw('z10_req_apply_unnamed_row', 'gu(a, m[1], 3): g without a clause of its own, a row for its unnamed parameter; expected: F L7 only', [TAUT, HQ, GU], [
 'int ok(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gu(a, m[1], 3) == -1); return a[0] + m[0][0]; }',
 'int bad1(void) { int a[3] = {5, 6, 7}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(gu(a, m[1], 3) == 5); /*W @L*/ return a[0] + m[0][0]; }'])
print(len(os.listdir(os.path.join(H, 'e2'))), len(os.listdir(Z)))
