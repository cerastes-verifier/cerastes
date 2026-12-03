#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 3))
{
  int *q = p;
  int *e = p + 3;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && q == &p[i] && e == &p[3])
  CERASTES_DECREASES(4 - i)
  while (q <= e) {
    s = *q;
    q = q + 1;
    i++;
  }
  return s;
}
