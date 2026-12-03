#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(int c) { int a[4] = {1, 2, 3, 4};
 CERASTES_CHECK(cerastes_forall(nonneg, c ? &a[1] : a, 2));
 return a[0]; }
