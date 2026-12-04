#!/usr/bin/env python3
# audit C-e, the orchestrator's addendum (the internal error "the pointer a quantified read subscripts is not a variable (a call binds it to a local)"): variants, run on e2-j44 and on the main checkout's binary
import os
A = os.path.dirname(os.path.abspath(__file__))
H = '// audit C-e addendum: %s\n#include <cerastes.h>\n'
MINFIRST = '''CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
'''
MN = '''CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
'''
PF = '''CERASTES_PURE bool same_or_nn(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a == b || a[i] >= 0; }
CERASTES_PURE int pf(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(same_or_nn, a, b, n)) { return a[0]; }
'''
G1 = 'int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && n == 1 && minfirst(q, n) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }\n'
G2 = 'int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && n == 1 && q[0] >= 0 && mn(q, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }\n'
GPF = 'int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && 1 <= n && pf(q, q, n) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }\n'
GPFW = 'int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && 1 <= n && cerastes_forall(same_or_nn, q, q, n) && pf(q, q, n) >= -5) CERASTES_ENSURES(r, cerastes_reads_range(q, n)) { (void)q; (void)n; return 0; }\n'
files = {
 'p/q01_minfirst_n1_array.c': H % 'no pointer used as a value: minfirst(q, 1) with no written quantifier over q in g; a call with an array; no offset anywhere' + MINFIRST + G1 + 'int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 1) + a[0]; }\n',
 'p/q02_mn_n1_array.c': H % 'the indexed-only clause: mn(q, 1) with q[0] >= 0 and no written quantifier over q in g; a call with an array' + MN + G2 + 'int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 1) + a[0]; }\n',
 'p/q03_pf_written_forall_array.c': H % 'c_array with a written quantifier over q in g (q is then bound at the call)' + PF + GPFW + 'int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 3) + a[0]; }\n',
 'p/q04_pf_pointer_variable.c': H % 'c_array called with a pointer variable' + PF + GPF + 'int caller(void) { int a[4] = {1, 2, 3, 4}; const int *s = a; return g(s, 3) + a[0]; }\n',
 'p/q05_pf_parameter.c': H % 'c_array called with a parameter' + PF + GPF + 'int caller(const int *p) CERASTES_REQUIRES(cerastes_reads_range(p, 3)) CERASTES_ENSURES(r, cerastes_reads_range(p, 3)) { return g(p, 3); }\n',
 'p/q06_pf_code_offset.c': H % 'c_array called with a + 1 (pointer arithmetic in code, session 1)' + PF + GPF + 'int caller(void) { int a[4] = {1, 2, 3, 4}; return g(a + 1, 3) + a[0]; }\n',
 'p/q07_pf_variable_offset.c': H % 'c_array called with a pointer variable set to a + 1' + PF + GPF + 'int caller(void) { int a[4] = {1, 2, 3, 4}; const int *s = a + 1; return g(s, 3) + a[0]; }\n',
 'p/q10_workaround_alone.c': H % 'the workaround of the new message with the fact stated over p only (no written quantifier over q), no caller' + MN + 'int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && cerastes_forall(nonneg, p, n) && q == p + 1 && mn(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1)) { (void)p; (void)q; (void)n; return 0; }\n',
 'p/q11_workaround_caller_array.c': H % 'the same with a caller that passes a + 1' + MN + 'int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && cerastes_forall(nonneg, p, n) && q == p + 1 && mn(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1)) { (void)p; (void)q; (void)n; return 0; }\nint caller(void) { int a[4] = {1, 2, 3, 4}; return f(a, a + 1, 4) + a[0]; }\n',
 'p/q12_workaround_caller_variable.c': H % 'the same with a caller that passes a pointer variable' + MN + 'int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && cerastes_forall(nonneg, p, n) && q == p + 1 && mn(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1)) { (void)p; (void)q; (void)n; return 0; }\nint caller(void) { int a[4] = {1, 2, 3, 4}; const int *s = a + 1; return f(a, s, 4) + a[0]; }\n',
 'p/q14_no_offset_analog.c': H % 'the no-offset analog (q == p), a caller that passes the array twice: the form the base has' + MN + 'int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && n <= 4 && cerastes_forall(nonneg, p, n) && q == p && mn(q, n) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n)) { (void)p; (void)q; (void)n; return 0; }\nint caller(void) { int a[4] = {1, 2, 3, 4}; return f(a, a, 4) + a[0]; }\n',
 'p/q15_pf_ensures_array.c': H % 'the application in the ENSURES only of the called function; a call with an array' + PF + 'int g(const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(q, n) && 1 <= n) CERASTES_ENSURES(r, cerastes_reads_range(q, n) && pf(q, q, n) >= r) { (void)n; return q[0]; }\nint caller(void) { int a[4] = {1, 2, 3, 4}; return g(a, 3) + a[0]; }\n',
}
for name, text in files.items():
    with open(os.path.join(A, name), 'w') as fh:
        fh.write(text)
print(len(files), 'files written')
