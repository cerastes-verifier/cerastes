#include <cerastes.h>
#include <stdbool.h>
#include <stddef.h>

void tie(char **pp, char ***ppp, char *q)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_reads(*ppp) && *ppp == pp)
    CERASTES_ENSURES(cerastes_owns(*pp) && cerastes_reads(*ppp) && **ppp == cerastes_old(**ppp) && *pp == q);

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = &y[0];
  char **pp = &p;
  tie(&p, &pp, &y[0]);
  return 1;
}
