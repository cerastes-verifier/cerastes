#include "k.h"
int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    keep_slot(&K[1]);
    i++;
  }
  return 0;
}
