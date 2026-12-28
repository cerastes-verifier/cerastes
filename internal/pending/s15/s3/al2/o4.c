#include <cerastes.h>
CERASTES_PURE bool pos_at(int i, const int *p, int n)
{
  return !(0 <= i && i < n) || 0 <= p[i];
}
static const int T[3] = {-1, 2, 3};
int o4(const int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 < n && n < 100 && cerastes_forall(pos_at, p, n) && p[1] < 100 && 0 <= i && i < 3 && T[i] < 100 && 100 / (T[i] + 1) < 1000)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n))
{
  return i;
}
