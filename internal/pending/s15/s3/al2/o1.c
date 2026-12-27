#include <cerastes.h>
static const int T[3] = {1, 2, 3};
int o1(int *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < 3 && i < n && T[i] < 9)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && T[i] < 9 && 100 / (p[i] - cerastes_old(p[i]) + 1) >= -100)
{
  p[i] = 0;
  return 0;
}
