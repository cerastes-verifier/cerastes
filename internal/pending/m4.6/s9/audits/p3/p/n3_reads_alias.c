#include <cerastes.h>
#include <stddef.h>

char *g2(char **pp, char **qq, char *a)
    CERASTES_REQUIRES(cerastes_owns(*pp) && cerastes_reads(*qq))
    CERASTES_ENSURES(r, cerastes_owns(*pp) && cerastes_reads(*qq) && *pp == a && r == *qq);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL; char *t = g2(&p, &p, &x[1]);
  return 1;
}
