#include <cerastes.h>
#include <stdlib.h>
struct pt { int x; int y; };
void init(struct pt *p CERASTES_MUST_INIT, int n) CERASTES_REQUIRES(0 <= n && cerastes_owns_range(p, n)) CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) { p[i].x = 0; p[i].y = 0; i = i + 1; }
}
