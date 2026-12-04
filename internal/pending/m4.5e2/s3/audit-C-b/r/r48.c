#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { E0, E1, E2 };
int g[8]; int *gp;
CERASTES_PURE int two(void) { return 2; }
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
int f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) CERASTES_DECREASES(n) { if (n > 1) { return f(p, n - 1); } return 0; }
int w(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + 1, n) && 1 <= n && n <= 100) CERASTES_ENSURES(r, cerastes_owns_range(p + 1, n)) CERASTES_DECREASES(n) { if (n > 1) { return w(p + 1, n); } return 0; } /* W L10 */
