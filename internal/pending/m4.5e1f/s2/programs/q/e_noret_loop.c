#include "k.h"
void f(void)
{
  keep_slot(&K[1]);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i < 4)
  while (1) {
    int v = K[i];
    (void)v;
    i = (i + 1) % 4;
  }
}
