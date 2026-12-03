#include <cerastes.h>
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    *((a + 1) + 1) = 5;
    i++;
  }
  return a[2];
}
