#include "n_b.h"
using namespace B;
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
