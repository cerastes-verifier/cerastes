#include <cerastes.h>
CERASTES_PURE static bool ok2(int x) { return x == 2; }
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int r = get();
  CERASTES_CHECK(r == 2);
#ifdef AUD
  printf("%d\n", (r == 2) ? 1 : 0);
#endif
  return 0;
}
