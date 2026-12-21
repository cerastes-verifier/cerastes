#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void adv(char **pp)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_old(*pp) <= *pp);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char *p = NULL;
  adv(&p);
  return 1;
}
