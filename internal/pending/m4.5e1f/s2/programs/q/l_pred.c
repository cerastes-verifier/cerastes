#include "k.h"
CERASTES_PREDICATE bool box(const int *x)
{
  return cerastes_reads(*x);
}
static void stash(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(box(x))
{
  CERASTES_FOLD(box(x));
}
void f(void)
{
  stash(&K[1]);
}
