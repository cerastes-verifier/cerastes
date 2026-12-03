#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == 3)
{
  int *q = p;
  int *e = p + 3;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == &p[i] && e == &p[3])
  CERASTES_DECREASES(3 - i)
  while (q < e) {
    q = q + 1;
    i++;
  }
  return i;
}
