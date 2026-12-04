#!/usr/bin/env python3
# audit C-e: writes the new probe sources under n/ (decisive routes), h/ (the hunt), w/ (workarounds).  Each file: line 1 comment, line 2 include, then the preamble, then the body.
import os
A = os.path.dirname(os.path.abspath(__file__))
MN = '''CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
'''
MINFIRST = '''CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
'''
F2 = '''CERASTES_PURE bool ge_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0]; }
CERASTES_PURE int m2(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n)) { return a[0]; }
'''
F1 = '''CERASTES_PURE bool gidx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b]; }
CERASTES_PURE int mi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n)) { return a[0]; }
'''
CON = 'int f(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && %s) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; (void)c; return 0; }\n'
CHK = 'int f(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(%s); (void)c; return a[0]; }\n'
files = {}
def put(name, pre, body, note):
    files[name] = '// audit C-e: ' + note + '\n#include <cerastes.h>\n' + pre + body

# ---- n: decisive routes (the guard must not be reached; right verdicts) ----
put('n/n01_call_f2.c', F2, '''int fm(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge_b0, a, b, n) && m2(a, b, n) >= 5) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && r == m2(a, b, n)) { (void)n; (void)b; return a[0]; }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; int r = fm(a + 1, b, 3); CERASTES_CHECK(r == 5); return r; }
int bad1(void) { int a[4] = {9, 4, 6, 7}; int b[3] = {5, 0, 0}; int r = fm(a + 1, b, 3); /*W L7*/ return r; }
int bad2(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; int r = fm(&a[1], b, 3); CERASTES_CHECK(r == 9); /*W L8*/ return r; }
''', 'an ordinary call at an offset of a function whose contract applies a quantified callee to its bare formals (F2 clause); expected: F L7 L8 only')
put('n/n02_call_f1.c', F1, '''int fi(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(gidx, a, b, n) && mi(a, b, n) >= 5) CERASTES_ENSURES(r, cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && r == mi(a, b, n)) { (void)n; (void)b; return a[0]; }
int ok(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int r = fi(a + 1, b, 3); CERASTES_CHECK(r == 5); return r; }
int bad1(void) { int a[4] = {9, 4, 6, 7}; int b[2] = {5, 5}; int r = fi(a + 1, b, 3); /*W L7*/ return r; }
int bad2(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int r = fi(&a[1], b, 3); CERASTES_CHECK(r == 9); /*W L8*/ return r; }
''', 'the same with F1 clause; expected: F L7 L8 only')
TAUT2 = '''CERASTES_PURE bool taut_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0] || a[i] < b[0]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(taut_b0, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n) { return hh(a, b, n); }
'''
put('n/n03_nested_f2_check.c', TAUT2, '''int ok(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 5); return a[0] + b[0]; }
int bad(void) { int a[4] = {9, 5, 6, 7}; int b[3] = {5, 0, 0}; CERASTES_CHECK(gg(a + 1, b, 3) == 9); /*W L7*/ return a[0] + b[0]; }
''', 'g without a quantified clause applies h with one (F2 clause, a tautology) in its body; g at an offset in a check; expected: F L7 only')
put('n/n04_nested_f2_contract.c', TAUT2, '''int ok(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[1]; }
int bad(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[0]; /*W L7*/ }
''', 'the same in an ensures; expected: F L7 only')
TAUT1 = '''CERASTES_PURE bool taut_idx(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[a == b] || a[i] < b[a == b]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n && cerastes_forall(taut_idx, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, 2) && 1 <= n) { return hh(a, b, n); }
'''
put('n/n05_nested_f1_check.c', TAUT1, '''int ok(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; CERASTES_CHECK(gg(a + 1, b, 3) == 5); return a[0] + b[0]; }
int bad(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; CERASTES_CHECK(gg(a + 1, b, 3) == 9); /*W L7*/ return a[0] + b[0]; }
''', 'the nested route with F1 clause in a check; expected: F L7 only')
put('n/n06_nested_f1_inv.c', TAUT1, '''int ok(void) { int a[4] = {9, 5, 6, 7}; int b[2] = {5, 5}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && gg(a + 1, b, 3) == 5) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + b[0]; }
''', 'the nested route with F1 clause in a loop invariant; expected: V')

# ---- w: the workarounds ----
put('w/w1_contract.c', MINFIRST, '''int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && q == p + 1 && cerastes_forall(ge_first, q, n - 1) && minfirst(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && r == minfirst(q, n - 1)) { (void)n; (void)p; return q[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; int r = f(a, a + 1, 4); CERASTES_CHECK(r == 1); return r; }
int bad1(void) { int a[4] = {9, 3, 2, 3}; int r = f(a, a + 1, 4); /*W L7: a[1] is not the minimum*/ return r; }
int bad2(void) { int a[4] = {9, 1, 2, 3}; int r = f(a, a + 1, 4); CERASTES_CHECK(r == 9); /*W L8*/ return r; }
int bad3(void) { int a[4] = {9, 1, 2, 3}; int r = f(a, a + 2, 4); /*W L9: q != p + 1*/ return r; }
int fw(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && q == p + 1 && cerastes_forall(ge_first, q, n - 1) && minfirst(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && r == minfirst(q, n - 1)) { (void)n; (void)q; return p[0]; /*W L10*/ }
''', 'the contract workaround `q == p + 1 && g(q, ...)` with callers; expected: F L7 L8 L9 L10 only')
put('w/w2_check.c', MN, '''int ok(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
int ok2(void) { int a[4] = {-9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
int bad1(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 9); /*W L7*/ return a[0]; }
int bad2(void) { int a[4] = {9, 1, -2, 3}; const int *q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); /*W L8: a[2] < 0*/ return a[0]; }
int bad3(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 2; CERASTES_CHECK(mn(q, 3) == 2); /*W L9: past the end*/ return a[0]; }
int ok3(void) { int a[4] = {9, 1, 2, 3}; const int *q = &a[1]; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }
''', 'the check workaround, a pointer variable set to a + 1; expected: F L7 L8 L9 only')
put('w/w3_inv.c', MN, '''int ok(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mn(q, 3) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }
''', 'the invariant workaround; expected: V')
put('w/w3_inv_wrong.c', MN, '''int bad(void) { int a[4] = {9, 1, 2, 3}; const int *q = a + 1; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mn(q, 3) == 9) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }
''', 'the invariant workaround, wrong; expected: F L5')
put('w/w4_check_param.c', MN, '''int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p + 1; CERASTES_CHECK(mn(q, n - 1) == p[1]); return p[0]; }
int bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p + 1; CERASTES_CHECK(mn(q, n - 1) == p[0]); /*W L6*/ return p[0]; }
int bad2(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p + 1; CERASTES_CHECK(mn(q, n) == p[1]); /*W L7: one past*/ return p[0]; }
''', 'the check workaround over a parameter; expected: F L6 L7 only')

# ---- h: the hunt: a quantified callee at an offset in another VIR shape, or in another position ----
def both(tag, expr_con, expr_chk, note, pre=MN):
    if expr_con is not None:
        put('h/%s_con.c' % tag, pre, CON % expr_con, note + ' (contract); the application is at L5')
    if expr_chk is not None:
        put('h/%s_chk.c' % tag, pre, CHK % expr_chk, note + ' (check); the application is at L5')
both('h01_cond', 'mn(c ? p + 1 : p, 2) >= 0', 'mn(c ? a + 1 : a, 2) >= 0', 'a conditional argument')
both('h01b_cond_same', 'mn(c ? p + 1 : p + 1, 2) >= 0', 'mn(c ? a + 1 : a + 1, 2) >= 0', 'a conditional argument, both arms at an offset')
both('h02_cast', 'mn((const int *)(p + 1), 2) >= 0', 'mn((const int *)(a + 1), 2) >= 0', 'a cast argument')
both('h02b_cast_void', 'mn((const int *)(const void *)(p + 1), 2) >= 0', 'mn((const int *)(void *)(a + 1), 2) >= 0', 'a cast through void *')
both('h03_paren', 'mn(((p + 1)), 2) >= 0', 'mn(((a) + (1)), 2) >= 0', 'a parenthesised argument')
both('h04_comma', 'mn((0, p + 1), 2) >= 0', 'mn((0, a + 1), 2) >= 0', 'a comma argument')
both('h04b_comma_void', 'mn(((void)0, p + 1), 2) >= 0', 'mn(((void)0, a + 1), 2) >= 0', 'a comma argument with a void left operand')
both('h13a_nested', 'mn((p + 1) + 1, 1) >= 0', 'mn((a + 1) + 1, 1) >= 0', 'an offset of an offset')
both('h13b_nested_amp', 'mn(&(&p[1])[1], 1) >= 0', 'mn(&(&a[1])[1], 1) >= 0', '&(&p[1])[1]')
both('h13c_amp_star', 'mn(&*(p + 1), 2) >= 0', 'mn(&*(a + 1), 2) >= 0', '&*(p + 1)')
both('h13d_plus_minus', 'mn(p + 2 - 1, 2) >= 0', 'mn(a + 2 - 1, 2) >= 0', 'p + 2 - 1')
both('h13e_c_plus', 'mn(1 + p, 2) >= 0', 'mn(1 + a, 2) >= 0', '1 + p')
both('h13f_zero', 'mn(p + 0, 2) >= 0', 'mn(&a[0], 2) >= 0', 'p + 0 and &a[0]')
both('h23a_minus', 'mn(p - 1, 2) >= 0', 'mn(a - 1, 2) >= 0', 'p - 1 (older text)')
both('h23b_neg', 'mn(&p[-1], 2) >= 0', 'mn(&a[-1], 2) >= 0', '&p[-1] (older text)')
both('h23c_var', 'mn(p + c, 2) >= 0', 'mn(a + c, 2) >= 0', 'p + c with a variable (older text)')
both('h23d_expr', 'mn(p + (2 - 1), 2) >= 0', 'mn(a + (2 - 1), 2) >= 0', 'p + (2 - 1) (older text)')
IDF = MN + 'CERASTES_PURE int idf(int x) { return x; }\n'
put('h/h10a_arg_of_app_con.c', IDF, CON % 'idf(mn(p + 1, 2)) >= 0', 'an argument of another application (contract); the application is at L6')
put('h/h10a_arg_of_app_chk.c', IDF, CHK % 'idf(mn(a + 1, 2)) >= 0', 'an argument of another application (check); the application is at L6')
GEK = MN + 'CERASTES_PURE bool gek(int i, const int *a, int k, int n) { return !(0 <= i && i < n) || a[i] >= k; }\n'
put('h/h10b_trailing_arg_con.c', GEK, CON % 'cerastes_forall(gek, p, mn(p + 1, 2), n)', 'a trailing argument of a written quantifier (contract); the application is at L6')
both('h10c_cond_arm', '(n > 3 ? mn(p + 1, 2) : 0) >= 0', '(c > 3 ? mn(a + 1, 2) : 0) >= 0', 'in a ?: arm')
both('h10d_or', '(n > 100 || mn(p + 1, 2) >= 0)', '(c > 100 || mn(a + 1, 2) >= 0)', 'under ||')
both('h10e_not', '!(mn(p + 1, 2) < 0)', '!(mn(a + 1, 2) < 0)', 'under !')
put('h/h10f_old_ens.c', MN, 'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_old(mn(p + 1, 2)) >= 0) { (void)p; (void)n; return 0; }\n', 'under old in an ensures; L5')
put('h/h10g_decreases.c', MN, 'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3) CERASTES_DECREASES(3 - i + mn(p + 1, 2)) while (i < 3) { i++; } return p[0]; }\n', 'in a measure; L5')
put('h/h10h_pure_body.c', MN, 'CERASTES_PURE int w(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 3 <= n && cerastes_forall(nonneg, a, n)) { return mn(a + 1, 2); }\nint f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && w(p, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }\n', 'in a pure body; L5')
put('h/h10i_pure_requires.c', MN, 'CERASTES_PURE int w(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 3 <= n && cerastes_forall(nonneg, a, n) && mn(a + 1, 2) >= 0) { return a[0]; }\nint f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && w(p, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }\n', 'in a pure function requires; L5')
put('h/h10j_ensures_result.c', MN, 'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && mn(p + 1, 2) >= r) { (void)n; return p[1]; }\n', 'in an ensures; L5')
put('h/h10k_do_once.c', MN, 'int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_INVARIANT(mn(a + 1, 3) == 1) do { a[0] = 0; } while (0); return a[0]; }\n', 'a do-once invariant; L5')
put('h/h10l_inv.c', MN, 'int f(void) { int a[4] = {9, 1, 2, 3}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mn(&a[1], 3) == 1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0]; }\n', 'a loop invariant; L5')
# the callee's quantified clause in other places of its contract
def callee(tag, req, ens, note):
    pre = 'CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }\nCERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(%s)%s { return a[0]; }\n' % (req, (' CERASTES_ENSURES(r, %s)' % ens) if ens else '')
    put('h/%s_con.c' % tag, pre, CON % 'mn(p + 1, 2) >= 0', note + ' (contract); L5')
    put('h/%s_chk.c' % tag, pre, CHK % 'mn(a + 1, 2) >= 0', note + ' (check); L5')
callee('h16a_ens', 'cerastes_reads_range(a, n) && 1 <= n', 'cerastes_forall(nonneg, a, n) || r == a[0]', 'the clause in the callee ensures under ||')
callee('h16b_ens_plain', 'cerastes_reads_range(a, n) && 1 <= n', 'cerastes_forall(nonneg, a, n)', 'the clause in the callee ensures')
callee('h16c_or', 'cerastes_reads_range(a, n) && 1 <= n && (n > 100 || cerastes_forall(nonneg, a, n))', None, 'the clause under || in the callee requires')
callee('h16d_cond', 'cerastes_reads_range(a, n) && 1 <= n && (n > 100 ? true : cerastes_forall(nonneg, a, n))', None, 'the clause in a ?: arm of the callee requires')
put('h/h16e_second_requires_con.c', 'CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }\nCERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_REQUIRES(cerastes_forall(nonneg, a, n)) { return a[0]; }\n', CON % 'mn(p + 1, 2) >= 0', 'the clause in a second requires (contract); L5')
put('h/h16e_second_requires_chk.c', 'CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }\nCERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) CERASTES_REQUIRES(cerastes_forall(nonneg, a, n)) { return a[0]; }\n', CHK % 'mn(a + 1, 2) >= 0', 'the clause in a second requires (check); L5')
# several pointers
M2N = '''CERASTES_PURE bool nn2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || (a[i] >= 0 && b[i] >= 0); }
CERASTES_PURE int m2n(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(nn2, a, b, n)) { return a[0]; }
'''
for tag, args_c, args_k in (('h12a_twice', 'p + 1, p + 1', 'a + 1, a + 1'), ('h12b_second', 'p, p + 1', 'a, a + 1'), ('h12c_first', 'p + 1, p', 'a + 1, a'), ('h12d_two_offsets', 'p + 1, &p[2]', '&a[1], a + 2')):
    put('h/%s_con.c' % tag, M2N, CON % ('m2n(%s, 1) >= 0' % args_c), 'two pointer arguments: %s (contract); L5' % args_c)
    put('h/%s_chk.c' % tag, M2N, CHK % ('m2n(%s, 1) >= 0' % args_k), 'two pointer arguments: %s (check); L5' % args_k)
# a pointer parameter the callee's clause does not name
MU = '''CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
'''
put('h/h24a_unnamed_offset_chk.c', MU, CHK % 'mu(a, a + 1, 3) == -1', 'an offset pointer for a parameter the clause does not name (check); fail closed expected, L5')
put('h/h24b_unnamed_cond_chk.c', MU, 'int ok(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, c ? a + 1 : a, 3) == (c ? -1 : 9)); return a[0]; }\nint bad(int c) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, c ? a + 1 : a, 3) == 9); /*W L6*/ return a[0]; }\n', 'a conditional offset pointer for a parameter the clause does not name (check); not an argument the clause takes: expected F L6 only')
put('h/h24c_unnamed_offset_con.c', MU, CON % 'mu(p, p + 1, n) == -1', 'an offset pointer for a parameter the clause does not name (contract); L5')
put('h/h24d_unnamed_cond_con.c', MU, 'int ok(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == mu(p, c ? p + 1 : p, n)) { (void)n; return c ? -1 : p[0]; }\nint bad(const int *p, int n, int c) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == mu(p, c ? p + 1 : p, n)) { (void)n; (void)c; return p[0]; /*W L6*/ }\n', 'the same in an ensures; expected F L6 only')
# an integer argument that holds an offset pointer
MK = '''CERASTES_PURE bool gek(int i, const int *a, int k, int n) { return !(0 <= i && i < n) || a[i] >= k; }
CERASTES_PURE int mk(const int *a, int k, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(gek, a, k, n)) { return a[0]; }
'''
put('h/h09a_int_arg_chk.c', MK, 'int ok(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (a + 1 == a) ? 5 : 1, 4) == 9); return a[0]; }\nint bad(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (a + 1 != a) ? 5 : 1, 4) == 9); /*W L6: 1 >= 5 is false*/ return a[0]; }\n', 'an integer argument that holds an offset pointer (check); expected F L6 only (or an older refusal)')
put('h/h09b_int_arg_con.c', MK, 'int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(gek, p, 1, n) && mk(p, (p + 1 == p) ? 5 : 1, n) >= 1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }\nint bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(gek, p, 1, n) && mk(p, (p + 1 != p) ? 5 : 1, n) >= 1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; /*W L6: the precondition of mk does not follow*/ }\n', 'the same in a contract; expected F L6 only (or an older refusal)')
put('h/h09c_diff_arg_chk.c', MK, 'int ok(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (int)(&a[1] - a), 4) == 9); return a[0]; }\nint bad(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mk(a, (int)(&a[2] - a), 4) == 9); /*W L6*/ return a[0]; }\n', 'a pointer difference as the integer argument (check); expected F L6 only (or an older refusal)')
# inlined pointer variables
put('h/h05a_const_ptr_local_chk.c', MN, 'int ok(void) { int a[4] = {9, 1, 2, 3}; const int *const q = a + 1; CERASTES_CHECK(mn(q, 3) == 1); return a[0]; }\nint bad(void) { int a[4] = {9, 1, 2, 3}; const int *const q = a + 1; CERASTES_CHECK(mn(q, 3) == 9); /*W L6*/ return a[0]; }\n', 'a const pointer variable (check); expected F L6 only')
put('h/h05b_global_const_ptr_chk.c', MN, 'static int g[4] = {9, 1, 2, 3};\nint ok(void) CERASTES_REQUIRES(cerastes_reads(g)) CERASTES_ENSURES(r, cerastes_reads(g)) { const int *const q = g + 1; CERASTES_CHECK(mn(q, 3) >= 0 || true); return g[0]; }\n', 'a const pointer variable set to a global array plus a constant (check)')
put('h/h05c_file_const_ptr_chk.c', MN, 'static int g[4] = {9, 1, 2, 3};\nstatic const int *const gq = g + 1;\nint ok(void) CERASTES_REQUIRES(cerastes_reads(g)) CERASTES_ENSURES(r, cerastes_reads(g)) { CERASTES_CHECK(mn(gq, 3) >= 0 || true); return g[0]; }\n', 'a file-scope const pointer set to a global array plus a constant (check)')
put('h/h05d_constexpr_ptr.cpp', MN, 'static int g[4] = {9, 1, 2, 3};\nint ok() CERASTES_REQUIRES(cerastes_reads(g)) CERASTES_ENSURES(r, cerastes_reads(g)) { constexpr const int *q = g + 1; CERASTES_CHECK(mn(q, 3) >= 0 || true); return g[0]; }\n', 'a constexpr pointer set to a global array plus a constant (check, C++)')
put('h/h05e_param_reassigned_chk.c', MN, 'int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p; q = q + 1; CERASTES_CHECK(mn(q, n - 1) >= 0); return p[0]; }\nint bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n)) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { const int *q = p; q++; CERASTES_CHECK(mn(q, n) >= 0); /*W L6: one past*/ return p[0]; }\n', 'a stepped pointer variable (check); expected F L6 only')
# members and rows
put('h/h07a_member_elem_chk.c', MN, 'struct S { int x; int a[3]; };\nint f(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(&s.a[1], 2) == 2); return s.x; }\n', 'an element address of an array member (check); L6')
put('h/h07b_member_plus_chk.c', MN, 'struct S { int x; int a[3]; };\nint f(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(s.a + 1, 2) == 2); return s.x; }\n', 'an array member plus a constant (check); L6')
put('h/h07c_member_bare_chk.c', MN, 'struct S { int x; int a[3]; };\nint ok(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(s.a, 3) == 1); return s.x; }\nint bad(void) { struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mn(s.a, 3) == 9); /*W L7*/ return s.x; }\n', 'an array member, bare (check); not at an offset: an older refusal or F L7 only')
put('h/h07d_elem_member_chk.c', MN, 'struct P { int x; int y; };\nint ok(void) { struct P ps[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(mn(&ps[1].x, 1) == 3); return ps[0].x; }\nint bad(void) { struct P ps[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(mn(&ps[1].x, 1) == 1); /*W L7*/ return ps[0].x; }\n', 'the address of a member of an element (check); a MemberAddr over an ElemAddr: an older refusal or F L7 only')
put('h/h08a_row_chk.c', MN, 'int ok(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[1], 3) == 4); return m[0][0]; }\nint bad(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[1], 3) == 1); /*W L6*/ return m[0][0]; }\n', 'a row of a matrix as the argument (check)')
put('h/h08b_row0_chk.c', MN, 'int ok(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[0], 3) == 1); return m[0][0]; }\nint bad(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[0], 3) == 4); /*W L6*/ return m[0][0]; }\n', 'row 0 of a matrix as the argument (check)')
put('h/h08c_row_elem_chk.c', MN, 'int f(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(&m[1][1], 2) == 5); return m[0][0]; }\n', 'an element address inside a row (check); L5')
put('h/h08d_star_m_chk.c', MN, 'int f(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(*m, 3) == 1); return m[0][0]; }\n', '*m (check); L5')
# C++ lambda spelling in the callee
put('h/h06_lambda_forall.cpp', '', '[[cerastes::pure]] int mn(const int *a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n && cerastes::forall([](int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, a, n))]] { return a[0]; }\nint f(const int *p, int n) [[cerastes::requires(cerastes::reads_range(p, n) && 3 <= n && mn(p + 1, 2) >= 0)]] [[cerastes::ensures(r, cerastes::reads_range(p, n))]] { (void)p; (void)n; return 0; }\n', 'the lambda form cerastes::forall in the callee (C++)')
put('h/h06b_lambda_forall_chk.cpp', '', '[[cerastes::pure]] int mn(const int *a, int n) [[cerastes::requires(cerastes::reads_range(a, n) && 1 <= n && cerastes::forall([](int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }, a, n))]] { return a[0]; }\nint f() { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mn(a + 1, 2) >= 0); return a[0]; }\n', 'the lambda form cerastes::forall in the callee, check (C++)')
# a global array plus a constant in a contract (two rules can stack)
put('h/h11_global_con.c', MN, 'static int g[4] = {9, 1, 2, 3};\nint f(void) CERASTES_REQUIRES(cerastes_reads(g) && mn(g + 1, 3) >= 0) CERASTES_ENSURES(r, cerastes_reads(g)) { return g[0]; }\n', 'a global array plus a constant in a contract; L6; count the errors')
put('h/h11b_static_local_chk.c', MN, 'int f(void) { static int s[4] = {9, 1, 2, 3}; CERASTES_CHECK(mn(s + 1, 3) >= 0 || true); return s[0]; }\n', 'a static local array plus a constant in a check; L5')
# a multi-line application: where the error points
put('h/h14_multiline_con.c', MN, 'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) &&\n    mn(\n        p + 1,\n        2) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }\n', 'a multi-line application; the application starts at L6, its argument is at L7')
for name, text in files.items():
    path = os.path.join(A, name)
    os.makedirs(os.path.dirname(path), exist_ok=True)
    with open(path, 'w') as fh:
        fh.write(text)
print(len(files), 'files written')
