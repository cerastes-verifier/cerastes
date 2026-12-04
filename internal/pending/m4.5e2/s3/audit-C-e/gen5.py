#!/usr/bin/env python3
# audit C-e dating, second set: other element-address shapes the base may have accepted for a pointer parameter the callee's atoms and quantifier do not name
import os
A = os.path.dirname(os.path.abspath(__file__))
H = '// audit C-e dating: %s\n#include <cerastes.h>\n'
MU = '''CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
'''
NQ = '''CERASTES_PURE int mv(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return u == a ? a[0] : -1; }
'''
files = {
 'd/d08_unnamed_rowparam_con.c': H % 'a row of a row parameter for the unnamed pointer parameter (contract); L5' + MU + 'int f(const int *p, int m[][3], int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, m[1], n) == -1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)m; (void)n; return 0; }\n',
 'd/d09_unnamed_row3d_chk.c': H % 'a row of a three-dimensional local for the unnamed pointer parameter (check); L5' + MU + 'int f(void) { int a[4] = {9, 1, 2, 3}; int c[2][2][2] = {{{1, 2}, {3, 4}}, {{5, 6}, {7, 8}}}; CERASTES_CHECK(mu(a, c[1][0], 3) == -1); return a[0] + c[0][0][0]; }\n',
 'd/d10_unnamed_row_wrong_chk.c': H % 'the wrong twin of d03 (the base must fail it); L5' + MU + 'int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mu(a, m[1], 3) == 9); return a[0] + m[0][0]; }\n',
 'd/d11_unnamed_row_noquant_chk.c': H % 'the same row argument for a callee WITHOUT a quantified clause (must be unchanged: verified then F L5)' + NQ + 'int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mv(a, m[1], 3) == -1); return a[0] + m[0][0]; }\nint g(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mv(a, m[1], 3) == 9); /*W L5*/ return a[0] + m[0][0]; }\n',
 'd/d12_unnamed_global_row_chk.c': H % 'a row of a global matrix for the unnamed pointer parameter (check of main); L6' + MU + 'static int gm[2][3] = {{1, 2, 3}, {4, 5, 6}};\nint main(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, gm[1], 3) == -1); return 0; }\n',
 'd/d13_unnamed_row_inv.c': H % 'a matrix row for the unnamed pointer parameter in a loop invariant; L5' + MU + 'int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; int i = 0; CERASTES_INVARIANT(0 <= i && i <= 3 && mu(a, m[1], 3) == -1) CERASTES_DECREASES(3 - i) while (i < 3) { i++; } return a[0] + m[0][0]; }\n',
}
for name, text in files.items():
    with open(os.path.join(A, name), 'w') as fh:
        fh.write(text)
print(len(files), 'files written')
