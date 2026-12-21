#include <cerastes.h>
#include <stddef.h>

char *id(char *p)
    CERASTES_ENSURES(r, p <= r);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *q = id(NULL);
  (void)q;
  return 1;
}
