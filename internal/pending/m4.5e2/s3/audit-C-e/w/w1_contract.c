// audit C-e: the contract workaround `q == p + 1 && g(q, ...)` with callers; expected: F L7 L8 L9 L10 only
#include <cerastes.h>
CERASTES_PURE bool ge_first(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= a[0]; }
CERASTES_PURE int minfirst(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(ge_first, a, n)) { return a[0]; }
int f(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && q == p + 1 && cerastes_forall(ge_first, q, n - 1) && minfirst(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && r == minfirst(q, n - 1)) { (void)n; (void)p; return q[0]; }
int ok(void) { int a[4] = {9, 1, 2, 3}; int r = f(a, a + 1, 4); CERASTES_CHECK(r == 1); return r; }
int bad1(void) { int a[4] = {9, 3, 2, 3}; int r = f(a, a + 1, 4); /*W L7: a[1] is not the minimum*/ return r; }
int bad2(void) { int a[4] = {9, 1, 2, 3}; int r = f(a, a + 1, 4); CERASTES_CHECK(r == 9); /*W L8*/ return r; }
int bad3(void) { int a[4] = {9, 1, 2, 3}; int r = f(a, a + 2, 4); /*W L9: q != p + 1*/ return r; }
int fw(const int *p, const int *q, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && 3 <= n && n <= 4 && q == p + 1 && cerastes_forall(ge_first, q, n - 1) && minfirst(q, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n - 1) && r == minfirst(q, n - 1)) { (void)n; (void)q; return p[0]; /*W L10*/ }
