#include "k.h"
int main(void)
{
  keep_slot(&K[1]);
  keep_slot(&K[1]);
  int r = peek(&K[2], 2);
  CERASTES_CHECK(r == 3);
  return 0;
}
