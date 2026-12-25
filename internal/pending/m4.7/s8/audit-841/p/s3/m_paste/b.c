#include "h.h"
static int my_slot;
DECL(my);
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &my_slot);
#ifdef AUD
  printf("%d\n", (p == &my_slot) ? 1 : 0);
#endif
  return 0;
}
