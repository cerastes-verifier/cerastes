// audit C-c A.3: a callee with a quantified clause applied at an offset (apply_site_forall), three positions. W-marked lines must fail
#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE int firstnn(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n && cerastes_forall(nonneg, a, n)) CERASTES_ENSURES(r, r >= 0) { return a[0]; }
int c_ok(void) { int a[4] = {-1, 2, 3, 4}; CERASTES_CHECK(firstnn(a + 1, 3) == 2); return a[0]; }
int c_w(void) { int a[4] = {1, 2, 3, -4}; CERASTES_CHECK(firstnn(a + 1, 3) == 2); /*W*/
  return a[0]; }
int c_w1(void) { int a[4] = {1, -2, 3, 4}; CERASTES_CHECK(firstnn(&a[1], 3) == -2); /*W*/
  return a[0]; }
int c_short(void) { int a[4] = {1, 2, 3, -4}; CERASTES_CHECK(firstnn(a + 1, 2) == 2); return a[0]; }
int r_ok(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p + 1, n - 1) && firstnn(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int r_nofact(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && firstnn(p + 1, n - 1) >= 0) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int r_wrongfact(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n - 1) && firstnn(p + 1, n - 1) >= 0) /*W*/
    CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int r_subfact(const int *p, int n) CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && cerastes_forall(nonneg, p, n) && firstnn(p + 1, n - 1) >= 0) CERASTES_ENSURES(r, cerastes_reads_range(p, n)) { (void)p; (void)n; return 0; }
int i_ok(void) { int a[4] = {-1, 2, 3, 4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && firstnn(a + 1, 3) == 2) CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
int i_w(void) { int a[4] = {1, 2, 3, -4}; int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && firstnn(a + 1, 3) == 2) /*W*/
  CERASTES_DECREASES(3 - i) while (i < 3) { i++; }
  return a[0]; }
