#include "k.h"
int main(void)
{
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  int r = peek(K, 4);
  CERASTES_CHECK(r == 2);
  return 0;
}
