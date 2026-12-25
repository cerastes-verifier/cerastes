#include "h.h"
#ifdef AUD
#include <stdio.h>
#endif
int main(void)
{
  setter_fn *f = get_setter();
  struct s x = {0};
  f(&x);
  CERASTES_CHECK(x.cb == inc);
#ifdef AUD
  printf("%d\n", (x.cb == inc) ? 1 : 0);
#endif
  return 0;
}
