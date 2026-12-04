#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { E0, E1, E2 };
int g[8]; int *gp;
CERASTES_PURE int two(void) { return 2; }
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
void f(int *p, int n) CERASTES_REQUIRES(cerastes_owns_range(p + (0 - 1), n) && 1 <= n) { p[5] = 1; CERASTES_CHECK(0 == 1); }
int cl(void) { int a[4] = {1, 2, 3, 4}; f(a + 1, 2); return a[0]; } /* W L10 */
