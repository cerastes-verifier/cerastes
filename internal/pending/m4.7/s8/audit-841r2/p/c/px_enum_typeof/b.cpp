#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  slot = S(0);
  bump();
  CERASTES_CHECK(slot == S(1));
#ifdef AUD
  printf("%d\n", (slot == S(1)) ? 1 : 0);
#endif
  return 0;
}
