#include <cerastes.h>
#include <stddef.h>

void touch2(char **pp, char *q, int c)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *pp == cerastes_old(*pp) && *pp == q);

int g0(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
