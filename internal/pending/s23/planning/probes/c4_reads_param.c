#include <cerastes.h>
#include <stddef.h>
int get(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p && p != NULL)
{
  CERASTES_CHECK(p != NULL);
  int k = 0;
  CERASTES_INVARIANT(0 <= k && k <= 2 && p != NULL)
  CERASTES_INVARIANT(cerastes_reads(*p))
  CERASTES_DECREASES(2 - k)
  while (k < 2) {
    CERASTES_CHECK(p != NULL);
    k = k + 1;
  }
  return *p;
}
