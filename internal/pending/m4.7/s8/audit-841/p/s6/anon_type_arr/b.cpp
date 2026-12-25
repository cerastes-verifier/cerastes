#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  slot[1].x = 0;
  bump();
  CERASTES_CHECK(slot[1].x == 1);
#ifdef AUD
  printf("%d\n", (slot[1].x == 1) ? 1 : 0);
#endif
  return 0;
}
