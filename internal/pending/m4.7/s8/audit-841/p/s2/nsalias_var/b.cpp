namespace B { int slot; }
namespace Q = B;
#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  int *p = where();
  CERASTES_CHECK(p == &Q::slot);
#ifdef AUD
  printf("%d\n", (p == &Q::slot) ? 1 : 0);
#endif
  return 0;
}
