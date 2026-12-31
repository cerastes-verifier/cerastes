#include <cerastes.h>
struct pt { int x; int y; };
void fill(CERASTES_MUST_INIT struct pt *p, int n)
    CERASTES_REQUIRES(n >= 0 && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; p[i].y = 0; i += 1; }
}
