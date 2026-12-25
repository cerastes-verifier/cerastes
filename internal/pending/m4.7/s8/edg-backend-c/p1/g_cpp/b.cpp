#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  counter = 0;
  bump();
  CERASTES_CHECK(counter == 1);
#ifdef AUD
  printf("%d\n", (counter == 1) ? 1 : 0);
#endif
  return 0;
}
