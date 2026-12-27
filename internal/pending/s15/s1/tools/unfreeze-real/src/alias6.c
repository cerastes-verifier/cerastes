#include <cerastes.h>
#include <stddef.h>
static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int e6(const int *p)
  CERASTES_REQUIRES(cerastes_reads(*p))
  CERASTES_ENSURES(r, cerastes_reads(*p))
{
  const int k = 3;
  const int *c = p;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_reads(*c))
  CERASTES_DECREASES(3 - i)
  for (i = 0; i < 3; i++) {
    c = &k;
  }
  return 0;
}
