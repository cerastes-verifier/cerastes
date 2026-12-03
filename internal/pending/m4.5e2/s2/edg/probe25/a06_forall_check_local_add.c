#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(void) { int a[4] = {1, 2, 3, 4};
 CERASTES_CHECK(cerastes_forall(nonneg, a + 1, 3));
 (void)a[0]; return 0; }
