static _Alignas(8) char buf[1];
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  unsigned long r = where();
  CERASTES_CHECK(r == 8);
#ifdef AUD
  printf("%d\n", (r == 8) ? 1 : 0);
#endif
  return 0;
}
