#include <cerastes.h>
CERASTES_PURE bool le(int i, const int *a, int n) { return !(0 <= i && i < n - 1) || a[i] <= a[i + 1]; }
int f(void)
{
  int a[3] = {1, 5, 3};
  CERASTES_CHECK(cerastes_forall(le, a, 3));
  return a[0];
}
int g(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_INVARIANT(cerastes_forall(le, a, 3))
  do { a[2] = 4; } while (0);
  return a[0];
}
