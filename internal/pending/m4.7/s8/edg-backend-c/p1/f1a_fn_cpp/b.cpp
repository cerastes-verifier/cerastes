#include "h.h"
static int inc(int x) { return x > 0 ? 1 : 0; }
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  cb_fn *c = get();
  CERASTES_CHECK(c == inc);
#ifdef AUD
  printf("%d\n", (c == inc) ? 1 : 0);
#endif
  return 0;
}
