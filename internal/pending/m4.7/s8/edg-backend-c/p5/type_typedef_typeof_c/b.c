static char buf[2];
typedef __typeof__(buf) U;
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  unsigned long r = where();
  CERASTES_CHECK(r == 2);
#ifdef AUD
  printf("%d\n", (r == 2) ? 1 : 0);
#endif
  return 0;
}
