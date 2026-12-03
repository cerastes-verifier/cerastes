#include <cerastes.h>
CERASTES_PURE bool idx(const int *a, int i)
{
  return i >= 0;
}
int f(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(cerastes_forall(idx, a + 1, 2));
  return 0;
}
