#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  cb_t c = pick();
  CERASTES_CHECK(c == inc);
#ifdef AUD
  printf("%d\n", (c == inc) ? 1 : 0);
#endif
  return 0;
}
