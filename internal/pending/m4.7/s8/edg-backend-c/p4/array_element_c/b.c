#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  bump();
  CERASTES_CHECK(tab[1] == 1);
#ifdef AUD
  printf("%d\n", (tab[1] == 1) ? 1 : 0);
#endif
  return 0;
}
