#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int c, int n) CERASTES_REQUIRES((c || cerastes_owns_range(p + 1, n)) && 1 <= n && n <= 100) CERASTES_ENSURES(r, (c || cerastes_owns_range(p + 1, n))) { if (!c) { p[1] = 0; } return 0; }
int w(int *p, int c, int n) CERASTES_REQUIRES((c || cerastes_owns_range(p + 1, n)) && 1 <= n && n <= 100) CERASTES_ENSURES(r, (c || cerastes_owns_range(p + 1, n))) { if (!c) { p[0] = 0; } return 0; } /* W L9 */
