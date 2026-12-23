#include <cerastes.h>
#include <stdlib.h>
int probe(int *b, const int *p, const int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(b) && cerastes_reads(*p) && cerastes_reads(*q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(b) && cerastes_reads(*p) && cerastes_reads(*q))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    if (*p == i) {
      return *q;
    }
    i++;
  }
  return 0;
}
