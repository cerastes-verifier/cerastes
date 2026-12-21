#include <cerastes.h>
#include <stddef.h>
struct H { char **slot; };
void g2(struct H *h, char **pp, char *a, char *b)
    CERASTES_REQUIRES(cerastes_reads(*h) && cerastes_owns(*pp) && h->slot == pp)
    CERASTES_ENSURES(cerastes_reads(*h) && cerastes_owns(*pp) && *pp == a && *h->slot == b);
int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *p = NULL; struct H hh = { &p }; g2(&hh, &p, &x[1], &y[0]);
  return 1;
}
