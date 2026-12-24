#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
void go(v_fn *v, unop_fn *const *p) CERASTES_REQUIRES(v != NULL && cerastes_reads_range(p, 1)) CERASTES_ENSURES(cerastes_reads_range(p, 1)) { v(p); }
