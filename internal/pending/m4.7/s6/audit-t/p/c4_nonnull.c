#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static int lk(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1)) { return t[0](1); }
int use(void) { unop_fn *h[1] = {inc}; v_fn *v = lk; return v(h); }
