#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn *&t) CERASTES_REQUIRES(cerastes_owns(t)) CERASTES_ENSURES(cerastes_owns(t));
void go(v_fn *v) CERASTES_REQUIRES(v != nullptr) { unop_fn *h = inc; v(h); int y = h(1); }
