#include <cerastes.h>
#include <stdlib.h>
CERASTES_PURE bool le(int i, const int *a, int n) { return !(0 <= i && i + 1 < n) || a[i] <= a[i + 1]; }
void f(void)
{
  int a[3] = {1, 2, 3};
  CERASTES_CHECK(cerastes_forall(le, a, 3));
}
