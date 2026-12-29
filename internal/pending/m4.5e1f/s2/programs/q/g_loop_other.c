#include "k.h"
int main(void)
{
  keep_slot(&K[1]);
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_owns_range(a, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = i;
    i++;
  }
  return 0;
}
