#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  app::slot.x = 0;
  bump();
  CERASTES_CHECK(app::slot.x == 1);
#ifdef AUD
  printf("%d\n", (app::slot.x == 1) ? 1 : 0);
#endif
  return 0;
}
