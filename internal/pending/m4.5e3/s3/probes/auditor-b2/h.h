#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
struct I { bool used; int v; };
CERASTES_PURE bool x_nonneg(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x >= 0; }
CERASTES_PURE bool x_zero(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x == 0; }
CERASTES_PURE bool x_small(int k, const struct P *p, int m) { return !(0 <= k && k < m) || p[k].x <= 2147483647; }
CERASTES_PURE bool used_nonneg(int k, const struct I *p, int m) { return !(0 <= k && k < m) || !p[k].used || p[k].v >= 0; }
