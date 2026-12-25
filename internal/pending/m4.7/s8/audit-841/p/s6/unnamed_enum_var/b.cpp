#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  slot = A0;
  bump();
  CERASTES_CHECK(slot == B0);
#ifdef AUD
  printf("%d\n", (slot == B0) ? 1 : 0);
#endif
  return 0;
}
