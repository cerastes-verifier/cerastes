#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns_range(q + 2, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns_range(q + 2, n)) { p[1] = 1; q[2] = 2; return p[1] + q[2]; }
int cl(void) { int a[8] = {0, 0, 0, 0, 0, 0, 0, 0}; return f(a, a + 1, 2); } /* a[1..3) and a[3..5): disjoint */
int clw(void) { int a[8] = {0, 0, 0, 0, 0, 0, 0, 0}; return f(a, a, 2); } /* W L10: a[1..3) and a[2..4) */
