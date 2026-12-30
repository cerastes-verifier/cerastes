#include <cerastes.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool below4(int i, const int *ix, int n) { return !(0 <= i && i < n) || (0 <= ix[i] && ix[i] < 4); }
void f(int c, int k) {
  int b[4] = {1, 2, 3, -4};
  CERASTES_INVARIANT(c > 0 || (cerastes_forall(nonneg, b, 4) && b[k] >= 0))
  do { (void)b; } while (0);
}
