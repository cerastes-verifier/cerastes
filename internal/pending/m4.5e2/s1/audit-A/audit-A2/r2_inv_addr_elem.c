#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3) && r == p[2])
{
  int *q = p;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == &p[i])
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s = *q;
    q = q + 1;
    i++;
  }
  return s;
}
