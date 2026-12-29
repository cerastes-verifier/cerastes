#include "k.h"
int main(void)
{
  int a[3] = {0, 0, 0};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[i] = K[i];
    CERASTES_CHECK(a[i] == 1);
    i++;
  }
  return 0;
}
