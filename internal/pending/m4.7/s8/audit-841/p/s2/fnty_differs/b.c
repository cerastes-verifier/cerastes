#include <cerastes.h>
typedef int cb_fn(int x)
    CERASTES_ENSURES(r, r == 2);
#include "h.h"
static int two(int x)
    CERASTES_ENSURES(r, r == 2)
{ return 2; }
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int r = run(two);
  CERASTES_CHECK(r == 1);
#ifdef AUD
  printf("%d\n", (r == 1) ? 1 : 0);
#endif
  return 0;
}
