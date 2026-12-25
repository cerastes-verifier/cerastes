#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  struct holder h = { NULL };
  arm(&h);
  CERASTES_CHECK(h.cb == tag);
#ifdef AUD
  printf("%d\n", (h.cb == tag) ? 1 : 0);
#endif
  return 0;
}
