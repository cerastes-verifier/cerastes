// audit C-f z08_req_apply_f2_con: F2-shaped clause; a contract with callers; expected: F L7 L9 only
#include <cerastes.h>
CERASTES_PURE bool taut_b0(int i, const int *a, const int *b, int n) { return !(0 <= i && i < n) || a[i] >= b[0] || a[i] < b[0]; }
CERASTES_PURE int hh(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && cerastes_forall(taut_b0, a, b, n)) { return a[0]; }
CERASTES_PURE int gg(const int *a, const int *b, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && cerastes_reads_range(b, n) && 1 <= n && hh(a, b, n) >= 5) { return a[0]; }
int ok(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && gg(p + 1, q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[1]; }
int bad(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 3 <= n && gg(p + 1, q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == gg(p + 1, q, n - 1)) { (void)n; (void)q; return p[0]; /*W L7*/ }
int c_ok(void) { int a[4] = {9, 5, 6, 7}; int b[4] = {5, 0, 0, 0}; int r = ok(a, b, 4); CERASTES_CHECK(r == 5); return r; }
int c_bad(void) { int a[4] = {9, 4, 6, 7}; int b[4] = {5, 0, 0, 0}; int r = ok(a, b, 4); /*W L9*/ return r; }
