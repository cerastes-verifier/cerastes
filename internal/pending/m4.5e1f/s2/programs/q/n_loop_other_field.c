#include "k.h"
static int M = 0;
static const int N = 4;
int main(void)
{
  keep_slot(&N);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < N) {
    M = i;
    i++;
  }
  return 0;
}
