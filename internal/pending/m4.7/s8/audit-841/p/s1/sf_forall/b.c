enum { N = 2 };
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int t[2] = {5, 5};
  clear(t);
  CERASTES_CHECK(t[1] == 0);
#ifdef AUD
  printf("%d\n", (t[1] == 0) ? 1 : 0);
#endif
  return 0;
}
