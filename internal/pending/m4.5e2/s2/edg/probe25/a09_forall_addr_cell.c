#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(void) { int x = 1;
 CERASTES_CHECK(cerastes_forall(nonneg, &x, 1));
 return x; }
