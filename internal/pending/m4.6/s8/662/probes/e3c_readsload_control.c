// probe e3 control: a post-state load through a reads-only place is an INPUT: r == 1 || *pp == q is the input pair (*pp, q)
#include <cerastes.h>

int h(char **pp, char *q)
    CERASTES_REQUIRES(cerastes_reads(*pp))
    CERASTES_ENSURES(r, cerastes_reads(*pp) && (r == 1 || *pp == q));

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  char x[1] = {0};
  char y[1] = {0};
  char *c = &y[0];
  int s = h(&c, &x[1]);
  if (s != 0) {
    return 1;
  }
  return 0;
}
