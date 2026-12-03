#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 6)
{
  int a[3] = {1, 2, 3};
  int *q = a;
  int i = 0;
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && q == &a[i] && s == (i == 0 ? 0 : i == 1 ? 1 : i == 2 ? 3 : 6))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += *q;
    q = q + 1;
    i++;
  }
  return s;
}
