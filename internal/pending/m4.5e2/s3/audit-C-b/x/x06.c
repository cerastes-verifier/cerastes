#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(struct P *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i && i <= 100) CERASTES_ENSURES(r, cerastes_owns(p[i]) && p[i].x == 7) { p[i].x = 7; return 0; }
int w(struct P *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i && i <= 100) CERASTES_ENSURES(r, cerastes_owns(p[i])) { p[i + 1].x = 7; return 0; } /* W L9 */
int cl(void) { struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}}; (void)f(v, 2); CERASTES_CHECK(v[1].x == 2 && v[3].y == 4 && v[2].x == 7); return 0; }
int clw(void) { struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}}; (void)f(v, 2); CERASTES_CHECK(v[2].y == 3); return 0; } /* W L11 */
int clw2(void) { struct P v[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}}; (void)f(v, 4); return 0; } /* W L12 */
