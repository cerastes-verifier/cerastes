#include <cerastes.h>
#include <stddef.h>
static int slot;
int *where(void)
    CERASTES_ENSURES(r, r == &slot);
#ifndef PART_B
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &slot);
#ifdef AUD
  printf("%d\n", (p == &slot) ? 1 : 0);
#endif
  return 0;
}
#endif
