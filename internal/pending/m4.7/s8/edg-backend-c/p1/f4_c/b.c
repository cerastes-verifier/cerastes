#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  unop c = get();
  CERASTES_CHECK(c == tab[0]);
#ifdef AUD
  printf("%d\n", (c == tab[0]) ? 1 : 0);
#endif
  return 0;
}
