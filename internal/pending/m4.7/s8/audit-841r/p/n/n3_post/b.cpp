#include "h.h"
typedef __typeof__(slot) slot_t;
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  slot.x = 0;
  bump();
  CERASTES_CHECK(slot.x == 1);
#ifdef AUD
  printf("%d\n", (slot.x == 1) ? 1 : 0);
#endif
  return 0;
}
