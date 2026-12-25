enum { N = 1 };
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int t[2] = {5, 5};
  put(t);
  CERASTES_CHECK(t[1] == 5);
#ifdef AUD
  printf("%d\n", (t[1] == 5) ? 1 : 0);
#endif
  return 0;
}
