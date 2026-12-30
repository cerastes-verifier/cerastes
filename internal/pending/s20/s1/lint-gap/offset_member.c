#include <cerastes.h>
struct M { int a[3]; int m; int n; };
void f(struct M* p, int n)
    CERASTES_REQUIRES(2 <= n && n < 100 && cerastes_owns_range(p + 1, n - 1))
    CERASTES_ENSURES(cerastes_owns_range(p + 1, n - 1))
{
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].n = i; i = i + 1; }
}
