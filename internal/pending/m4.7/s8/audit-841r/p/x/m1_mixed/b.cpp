#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int r = width();
  CERASTES_CHECK(r == (int)sizeof('a'));
#ifdef AUD
  printf("%d\n", (r == (int)sizeof('a')) ? 1 : 0);
#endif
  return 0;
}
