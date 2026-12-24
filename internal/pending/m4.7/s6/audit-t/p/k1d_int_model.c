#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(const int *t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1));
void go(v_fn *v) CERASTES_REQUIRES(v != NULL) { int h[1] = {1}; v(h); }
