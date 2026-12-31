#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
struct triple { int m0; int m1; int m2; };
static const struct triple A = {1, 2, 3};
void watch(const struct triple *p)
    CERASTES_REQUIRES(cerastes_live(p));
void keepm(const int *q)
    CERASTES_REQUIRES(cerastes_reads(*q));
int holder(struct triple *p)
    CERASTES_REQUIRES(cerastes_owns(p->m1))
    CERASTES_ENSURES(r, true)
{
  int v = A.m0;
  keepm(&p->m1);
  p->m1 = 7;
  return v;
}
