#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  struct holder h = {nullptr};
  set(&h);
  int same = 0;
  if (h.cb == tag) { same = 1; }
  CERASTES_CHECK(same == 1);
#ifdef AUD
  printf("%d\n", (same == 1) ? 1 : 0);
#endif
  return 0;
}
