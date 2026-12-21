#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void tie(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp))
    CERASTES_ENSURES(cerastes_owns(*pp) && *(pp + 0) == cerastes_old(*(pp + 0)) && *pp == q);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &x[1];
  tie(&p, &y[0]);
  return 1;
}
