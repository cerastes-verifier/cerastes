#include <cerastes.h>
CERASTES_PURE bool idx(int i, const int *a, int n)
{
  return i >= 0 || n > 0;
}
int f(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(cerastes_forall(idx, a + 1, 2));
  return a[0];
}
