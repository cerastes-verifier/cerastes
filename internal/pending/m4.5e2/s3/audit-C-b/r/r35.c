#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
enum E { E0, E1, E2 };
int g[8]; int *gp;
CERASTES_PURE int two(void) { return 2; }
CERASTES_PURE int h0(const int *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0]; }
CERASTES_PURE bool lt100(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] < 100; }
CERASTES_PURE int pf(const int *a) CERASTES_REQUIRES(cerastes_reads(a[0])) { return a[0]; }
int cl(void) { int a[2] = {5, 6}; CERASTES_CHECK(pf(a) == 5); return a[0]; }
int clw(void) { int a[2] = {5, 6}; CERASTES_CHECK(pf(a) == 6); return a[0]; } /* W L11 */
