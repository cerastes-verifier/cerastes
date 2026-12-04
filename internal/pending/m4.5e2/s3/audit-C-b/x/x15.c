#include <cerastes.h>
struct P { int x; int y; };
struct A { int a[3]; int z; };
void take1(int *q) CERASTES_REQUIRES(cerastes_owns(*q));
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int *q, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && cerastes_owns(*q) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n) && cerastes_owns(*q)) { p[1] = 1; *q = 2; return 0; }
int cl(void) { int a[4] = {0, 0, 0, 0}; return f(a, &a[0], 3); }
int clw(void) { int a[4] = {0, 0, 0, 0}; return f(a, &a[1], 3); } /* W L10 */
int clw2(void) { int a[4] = {0, 0, 0, 0}; return f(a, &a[3], 3); } /* W L11 */
