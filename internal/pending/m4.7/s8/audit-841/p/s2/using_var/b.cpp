namespace B { int slot; }
using B::slot;
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
#ifdef AUD
  printf("%d\n", (p == &slot) ? 1 : 0);
#endif
  return 0;
}
