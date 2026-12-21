#include <cerastes.h>
void chk(char *p, char **pp)
    CERASTES_REQUIRES(cerastes::reads(*p) && cerastes::owns(*pp))
    CERASTES_ENSURES(cerastes::reads(*p) && cerastes::owns(*pp) && cerastes::old(p <= *pp));

int f()
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *q = &y[0];
  chk(&x[0], &q);
  return 1;
}
