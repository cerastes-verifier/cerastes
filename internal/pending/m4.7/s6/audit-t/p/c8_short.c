#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 3)) CERASTES_ENSURES(cerastes_reads_range(t, 3));
static void lk(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 3)) CERASTES_ENSURES(cerastes_reads_range(t, 3)) { }
int use(void) { unop_fn *h[2] = {inc, inc}; v_fn *v = lk; v(h); return 0; }
