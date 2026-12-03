#include <cerastes.h>
#include <stddef.h>
int g[8];
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
int f(int n) CERASTES_REQUIRES(n > 3 && n < 8) { CERASTES_CHECK(cerastes_forall(nonneg, g + n, 2)); return 0; }
