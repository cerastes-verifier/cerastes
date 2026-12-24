#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1));
int counter(int x) { static int n = 0; n = x < 100 ? x : 0; return n; }
static void st(unop_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1)) { t[0] = counter; }
int use(void) { int a = counter(5); int b = counter(6); unop_fn *h[1] = {inc}; v_fn *v = st; v(h); CERASTES_CHECK(b == 7); if (h[0] != NULL) { int y = h[0](2); CERASTES_CHECK(y == 2); return y; } return 0; }
