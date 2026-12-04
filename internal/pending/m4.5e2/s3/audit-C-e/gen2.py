#!/usr/bin/env python3
# audit C-e: dating probes d/ (run with the main checkout's pre-session binary too) and text probes v/
import os
A = os.path.dirname(os.path.abspath(__file__))
MU = '''CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mu(const int *a, const int *u, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return u == a ? a[0] : -1; }
'''
MN = '''CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int mn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) { return a[0]; }
'''
H = '// audit C-e dating: %s\n#include <cerastes.h>\n'
files = {
 'd/d01_unnamed_amp_chk.c': H % 'an element address for a pointer parameter the callee neither reads nor quantifies (check); L5' + MU + 'int f(void) { int a[4] = {9, 1, 2, 3}; CERASTES_CHECK(mu(a, &a[1], 3) == -1); return a[0]; }\n',
 'd/d02_unnamed_amp_con.c': H % 'the same in a contract; L5' + MU + 'int f(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, &p[1], n) == -1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }\n',
 'd/d03_unnamed_row_chk.c': H % 'a matrix row for the unnamed pointer parameter (check); L5' + MU + 'int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mu(a, m[1], 3) == -1); return a[0] + m[0][0]; }\n',
 'd/d04_unnamed_member_elem_chk.c': H % 'an element address of an array member for the unnamed pointer parameter (check); L6' + MU + 'struct S { int x; int a[3]; };\nint f(void) { int a[4] = {9, 1, 2, 3}; struct S s = {9, {1, 2, 3}}; CERASTES_CHECK(mu(a, &s.a[1], 3) == -1); return a[0] + s.x; }\n',
 'd/d05_unnamed_row0_chk.c': H % 'row 0 of a matrix for the unnamed pointer parameter (check); L5' + MU + 'int f(void) { int a[4] = {9, 1, 2, 3}; int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mu(a, m[0], 3) == -1); return a[0] + m[0][0]; }\n',
 'd/d06_named_row_chk.c': H % 'a matrix row for the pointer the clause names (check); L5' + MN + 'int f(void) { int m[2][3] = {{1, 2, 3}, {4, 5, 6}}; CERASTES_CHECK(mn(m[1], 3) == 4); return m[0][0]; }\n',
 'd/d07_unnamed_ptr_elem_con.c': H % 'the element address over a second parameter for the unnamed pointer parameter (contract); L5' + MU + 'int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && mu(p, &q[1], n) == -1) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)q; (void)n; return 0; }\n',
 'v/v1_elem_owns.c': '// audit C-e text: an element atom with an offset the checker cannot compute; L3\n#include <cerastes.h>\nint f(int *p) CERASTES_REQUIRES(cerastes_owns(p[1 << 1])) CERASTES_ENSURES(r, cerastes_owns(p[1 << 1])) { return p[2]; }\n',
 'v/v2_elem_reads_star.c': '// audit C-e text: reads(*(p + c)); L3\n#include <cerastes.h>\nint f(const int *p) CERASTES_REQUIRES(cerastes_reads(*(p + (1 << 1)))) CERASTES_ENSURES(r, cerastes_reads(*(p + (1 << 1)))) { return p[2]; }\n',
 'v/v3_range.c': '// audit C-e text: a range atom at such an offset; L3\n#include <cerastes.h>\nint f(int *p, int n) CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p + (1 << 1), n)) CERASTES_ENSURES(r, cerastes_owns_range(p + (1 << 1), n)) { return p[2]; }\n',
 'v/v4_enum.cpp': '// audit C-e text: a C++ enumerator in an offset; L4\n#include <cerastes.h>\nenum E { N = 2 };\nint f(int *p, int n) CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p + (int)N, n)) CERASTES_ENSURES(r, cerastes_owns_range(p + (int)N, n)) { return p[2]; }\n',
 'v/v5_elem_marker.c': '// audit C-e text: other element atom spellings; L3\n#include <cerastes.h>\nint f(int *p) CERASTES_REQUIRES(cerastes_owns(*(p + (1 << 1)))) CERASTES_ENSURES(r, cerastes_owns(*(p + (1 << 1)))) { return p[2]; }\n',
 'v/v6_elem_cpp.cpp': '// audit C-e text: the C++ attribute spelling of an element atom; L3\n#include <cerastes.h>\nint f(int *p) [[cerastes::requires(cerastes::owns(p[1 << 1]))]] [[cerastes::ensures(r, cerastes::owns(p[1 << 1]))]] { return p[2]; }\n',
}
for name, text in files.items():
    with open(os.path.join(A, name), 'w') as fh:
        fh.write(text)
print(len(files), 'files written')
