#include "k.h"
CERASTES_PREDICATE void box(const int *x)
{
  cerastes_reads(*x);
}
static void stash(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(box(x) && cerastes_live(x))
{
  CERASTES_FOLD(box(x));
}
static void unstash(const int *x)
    CERASTES_REQUIRES(box(x))
    CERASTES_ENSURES(cerastes_reads(*x))
{
  CERASTES_UNFOLD(box(x));
}
void f(void)
{
  stash(&K[1]);
  int r = peek(K, 4);
  unstash(&K[1]);
  (void)r;
}
