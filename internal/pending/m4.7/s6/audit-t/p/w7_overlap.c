#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **a, unop_fn **b) CERASTES_REQUIRES(cerastes_owns_range(a, 1) && cerastes_reads_range(b, 1)) CERASTES_ENSURES(cerastes_owns_range(a, 1) && cerastes_reads_range(b, 1));
void go(v_fn *v) CERASTES_REQUIRES(v != NULL) { unop_fn *h[1] = {inc}; v(h, h); }
