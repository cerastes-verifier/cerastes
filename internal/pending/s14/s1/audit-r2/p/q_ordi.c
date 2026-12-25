#include <cerastes.h>
int w(const int *p, int k) CERASTES_REQUIRES(cerastes_reads(*p) && 0 <= k && k < 100) CERASTES_ENSURES(cerastes_reads(*p)) {
  CERASTES_INVARIANT(cerastes_reads(*p) && 0 <= k && k < 100)
  CERASTES_DECREASES(k)
  while (*p > k) { if (k == 0) { return 0; } k = k - 1; }
  int z = 0;
  return 1 / z;
}
