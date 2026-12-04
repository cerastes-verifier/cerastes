// audit C-f z03_req_apply_con: the same in a contract, with callers; expected: F L7 L9 L10 only
#include <cerastes.h>
CERASTES_PURE bool taut(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0 || a[i] < 0; }
CERASTES_PURE int hq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(taut, a, n)) { return a[0]; }
CERASTES_PURE int gq(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && hq(a, n) >= 5) { return a[0]; }
int ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && gq(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == gq(p + 1, n - 1)) { (void)n; return p[1]; }
int bad(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && gq(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == gq(p + 1, n - 1)) { (void)n; return p[0]; /*W L7*/ }
int c_ok(void) { int a[4] = {9, 5, 6, 7}; int r = ok(a, 4); CERASTES_CHECK(r == 5); return r; }
int c_bad1(void) { int a[4] = {9, 4, 6, 7}; int r = ok(a, 4); /*W L9: precondition (a[1] is 4)*/ return r; }
int c_bad2(void) { int a[4] = {9, 5, 6, 7}; int r = ok(a, 4); CERASTES_CHECK(r == 9); /*W L10*/ return r; }
