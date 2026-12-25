#include "g.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int r = where();
  CERASTES_CHECK(r == N);
#ifdef AUD
  printf("%d\n", (r == N) ? 1 : 0);
#endif
  return 0;
}
