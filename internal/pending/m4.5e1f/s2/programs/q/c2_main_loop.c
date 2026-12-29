#include "k.h"
int main(void)
{
  int s = 0;
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (K[i] == 3) { s += 1; }
    i++;
  }
  return 0;
}
