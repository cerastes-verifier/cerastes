#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE int first(const int *a, int n) CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n)) { return a[0]; }
int g[4];

int head(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && first(a, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 4) && r == first(a, 4))
{ return a[0]; }

int ghead(void)
    CERASTES_REQUIRES(cerastes_reads(g) && first(g, 4) >= 0)
    CERASTES_ENSURES(r, cerastes_reads(g) && r == first(g, 4))
{ return g[0]; }

void j06t(int *a)
    CERASTES_REQUIRES(cerastes_owns_range(a, 4) && cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns_range(a, 4) && cerastes_owns(g))
{
  a[0] = 3; g[0] = -5;
  (void)head(a);
  (void)ghead(); // <- L21 precondition
}
