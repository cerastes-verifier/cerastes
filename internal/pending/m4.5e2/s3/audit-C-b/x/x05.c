#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && p[1].x == 7) { p[1].x = 7; p[n].y = 1; return 0; }
int w(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { p[0].x = 7; return 0; } /* W L9 */
int w2(struct P *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) { p[n + 1].y = 7; return 0; } /* W L10 */
int cl(void) { struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}}; (void)f(v, 3); CERASTES_CHECK(v[0].x == 1 && v[0].y == 1 && v[1].x == 7); return 0; }
int clw(void) { struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}}; (void)f(v, 3); CERASTES_CHECK(v[3].x == 4); return 0; } /* W L12 */
int clw2(void) { struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}}; (void)f(v, 4); return 0; } /* W L13 */
