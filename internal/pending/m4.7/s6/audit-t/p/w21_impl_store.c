#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
typedef void v_fn(pos_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1) && t[0] != NULL);
static int big(int x) CERASTES_REQUIRES(10 <= x) { return x; }
static void im(pos_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1) && t[0] != NULL) { t[0] = big; }
int use(void) { pos_fn *h[1] = {pos}; v_fn *v = im; v(h); return h[0](1); }
