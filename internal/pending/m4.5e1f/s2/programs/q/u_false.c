#include "k.h"
static const int L[4] = {5, 6, 7, 8};
static int G = 1;
int main(void)
{

  keep_slot(&G);
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 8 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (L[i] == 7 && K[i] == 3) { s += 1; }
    i++;
  }
  CERASTES_CHECK(s == 9);
  return 0;
}
