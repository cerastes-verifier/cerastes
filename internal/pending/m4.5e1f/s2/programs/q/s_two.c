#include "k.h"
static const int L[4] = {5, 6, 7, 8};
int main(void)
{
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  keep_slot(&L[2]);
  keep_slot(&L[2]);
  int r = peek(K, 4);
  int t = peek(L, 4);
  int u = peek(K, 4);
  CERASTES_CHECK(r == 1 && t == 5 && u == 1);
  return 0;
}
