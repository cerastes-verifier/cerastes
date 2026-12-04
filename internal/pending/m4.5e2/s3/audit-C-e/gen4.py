#!/usr/bin/env python3
# audit C-e: the h12 and h11 probes again without the artifacts of the first set (h12: the clause had a guard that reads memory and its contract form named `nonneg`; h11: a qualifier conversion in a contract)
import os
A = os.path.dirname(os.path.abspath(__file__))
H = '// audit C-e: %s\n#include <cerastes.h>\n'
GE2 = '''CERASTES_PURE bool ge2(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[i]; }
CERASTES_PURE int m2g(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(ge2, a, b, n)) { return a[0]; }
'''
CON = 'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && %s) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }\n'
CHK = 'int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(%s); return a[0]; }\n'
files = {}
for tag, args_c, args_k in (('i12a_twice', 'p + 1, p + 1', 'a + 1, a + 1'), ('i12b_second', 'p, p + 1', 'a, a + 1'), ('i12c_first', 'p + 1, p', 'a + 1, a'), ('i12d_two_offsets', 'p + 1, &p[2]', '&a[1], a + 2')):
    files['h/%s_con.c' % tag] = H % ('two pointer arguments: %s (contract); L5' % args_c) + GE2 + CON % ('m2g(%s, 1) >= 0' % args_c)
    files['h/%s_chk.c' % tag] = H % ('two pointer arguments: %s (check); L5' % args_k) + GE2 + CHK % ('m2g(%s, 1) >= 0' % args_k)
MNW = '''CERASTES_PURE bool nonneg(int i, int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mnw(int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
'''
files['h/i11a_global_con.c'] = H % 'a global array plus a constant in a contract, no qualifier conversion; L6; count the errors' + MNW + 'static int g[4] = {9, 1, 2, 3};\nint f(void) CERASTES_REQUIRES(cerastes_reads(g) && mnw(g + 1, 3) >= 0) CERASTES_ENSURES(r, cerastes_reads(g)) { return g[0]; }\n'
files['h/i11b_global_amp_con.c'] = H % '&g[1] over a global array in a contract; L6' + MNW + 'static int g[4] = {9, 1, 2, 3};\nint f(void) CERASTES_REQUIRES(cerastes_reads(g) && mnw(&g[1], 3) >= 0) CERASTES_ENSURES(r, cerastes_reads(g)) { return g[0]; }\n'
files['h/i11c_global_bare_con.c'] = H % 'the bare global array in a contract (the older refusal, for the count)' + MNW + 'static int g[4] = {9, 1, 2, 3};\nint f(void) CERASTES_REQUIRES(cerastes_reads(g) && mnw(g, 3) >= 0) CERASTES_ENSURES(r, cerastes_reads(g)) { return g[0]; }\n'
files['h/i11d_global_chk.c'] = H % 'a global array plus a constant in a check of main; L6' + MNW + 'static int g[4] = {9, 1, 2, 3};\nint main(void) { CERASTES_CHECK(mnw(g + 1, 3) == 1); return 0; }\n'
files['h/i11e_global_var_chk.c'] = H % 'the workaround over a global array in main: a pointer variable; expected F L7 only' + MNW + 'static int g[4] = {9, 1, 2, 3};\nint main(void) { int *q = g + 1; CERASTES_CHECK(mnw(q, 3) == 1); return 0; }\nint other(void) CERASTES_REQUIRES(cerastes_reads(g)) CERASTES_ENSURES(r, cerastes_reads(g)) { int *q = g + 1; CERASTES_CHECK(mnw(q, 3) == 1); /*W L7: the contents are not known here*/ return 0; }\n'
for name, text in files.items():
    with open(os.path.join(A, name), 'w') as fh:
        fh.write(text)
print(len(files), 'files written')
