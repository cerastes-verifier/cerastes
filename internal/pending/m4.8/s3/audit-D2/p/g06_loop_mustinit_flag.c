#include <cerastes.h>
#include <stdlib.h>
void init(int *p CERASTES_MUST_INIT, int n) CERASTES_REQUIRES(0 <= n && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i] = 0; i = i + 1; }
}
