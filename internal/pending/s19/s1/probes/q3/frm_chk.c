#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool below4(int i, const int *ix, int n) { return !(0 <= i && i < n) || (0 <= ix[i] && ix[i] < 4); }
void f(int c, const int *ix)
  CERASTES_REQUIRES(cerastes_reads_range(ix, 2) && cerastes_forall(below4, ix, 2))
{
  int b[4] = {0, 0, 0, 0};
  CERASTES_CHECK(c > 0 || (cerastes_forall(below4, ix, 2) && b[ix[0]] == 0));
}
