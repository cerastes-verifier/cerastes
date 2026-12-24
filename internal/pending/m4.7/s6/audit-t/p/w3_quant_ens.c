#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop_fn **t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
typedef void v_fn(unop_fn **t, int n) CERASTES_REQUIRES(cerastes_owns_range(t, n)) CERASTES_ENSURES(cerastes_owns_range(t, n) && cerastes_forall(all_set, t, n));
static void im(unop_fn **t, int n) CERASTES_REQUIRES(cerastes_owns_range(t, n)) CERASTES_ENSURES(cerastes_owns_range(t, n)) { if (n > 0) { t[0] = NULL; } }
int use(void) { unop_fn *h[2] = {inc, inc}; v_fn *v = im; v(h, 2); return h[1](3); }
