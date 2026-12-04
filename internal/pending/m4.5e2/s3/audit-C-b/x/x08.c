#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int *f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p + 1) { (void)n; return p + 1; }
int *w(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && r == p + 1) { (void)n; return p + 2; } /* W L9 */
int cl(void) { int a[4] = {1, 2, 3, 4}; int *q = f(a, 3); CERASTES_CHECK(q == &a[1] && a[0] == 1); return *q; }
