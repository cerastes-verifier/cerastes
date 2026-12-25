#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  static int x;
  gp = &x;
  bump();
  CERASTES_CHECK(*gp == 1);
#ifdef AUD
  printf("%d\n", (*gp == 1) ? 1 : 0);
#endif
  return 0;
}
