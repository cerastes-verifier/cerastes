#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  T t = {1};
  slot = &t;
  bump();
  CERASTES_CHECK(slot == nullptr);
#ifdef AUD
  printf("%d\n", (slot == nullptr) ? 1 : 0);
#endif
  return 0;
}
