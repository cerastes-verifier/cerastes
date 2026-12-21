#include <cerastes.h>

char *id(char *p)
    CERASTES_ENSURES(r, p <= r);

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(nullptr);
  (void)q;
  return 1;
}
