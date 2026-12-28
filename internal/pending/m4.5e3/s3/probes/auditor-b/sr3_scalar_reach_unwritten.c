#include <cerastes.h>
CERASTES_PURE bool f1(int k, const int *a, const int *b, int m) { return !(0 <= k && k < m) || (k == 0 || a[k] <= 2147483647); }
int g(void) CERASTES_ENSURES(r, r == 0)
{ int a[2];
  int b[2] = {0, 0};
  a[0] = 5;
  CERASTES_CHECK(cerastes_forall(f1, a, b, 2));
  return b[0]; }
