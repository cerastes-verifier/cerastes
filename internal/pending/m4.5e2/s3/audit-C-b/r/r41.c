#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { E0, E1, E2 };
int g[8]; int *gp;
CERASTES_PURE int two(void) { return 2; }
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
void f(int *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(*(p + i)) && p[i] == 3) { p[i] = 3; }
void w(int *p, int i) CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i) CERASTES_ENSURES(cerastes_owns(*(p + i))) { p[i + 1] = 3; } /* W L10 */
