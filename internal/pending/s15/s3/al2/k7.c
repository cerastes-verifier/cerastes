#include <cerastes.h>
static const int T[3] = {1, 2, 3};
int k7(const int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && n <= 3 && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 100 / T[i])
{
  (void)p; (void)n;
  return 100 / T[i];
}
