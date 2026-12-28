#include <cerastes.h>
CERASTES_PURE bool f1(int k, const int *a, int m) { return !(0 <= k && k < m + 1) || a[k] == 5 || a[k] >= 0; }
int g(void) CERASTES_ENSURES(r, r == 0)
{ int a[2];
  a[0] = 5; a[1] = 1;
  CERASTES_CHECK(cerastes_forall(f1, a, 2));
  return 0; }
