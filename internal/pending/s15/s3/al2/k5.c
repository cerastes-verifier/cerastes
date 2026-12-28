#include <cerastes.h>
static const int T[3] = {1, 2, 3};
static const int U[5] = {4, 5, 6, 7, 8};
int k5(const int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && n <= 3 && 0 <= i && i < 3)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == T[i] / U[i])
{
  (void)p; (void)n;
  return T[i] / U[i];
}
