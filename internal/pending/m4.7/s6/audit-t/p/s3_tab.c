#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1));
static void st(unop_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1)) { }
static int run(void) { static int m = 0; m = 4; unop_fn *h[1] = {inc}; v_fn *v = st; v(h); CERASTES_CHECK(m == 4); return m; }
int use(void) { return run(); }
