#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int nn_fn(int x) CERASTES_ENSURES(r, r >= 0);
static int five(int x) CERASTES_ENSURES(r, r >= 0) { return 5; }
static int neg(int x) { return -1; }
typedef int v_fn(nn_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(cerastes_reads_range(t, 1));
typedef int v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(cerastes_reads_range(t, 1));
int go(v_fn *v) CERASTES_REQUIRES(v != NULL) { unop_fn *h[1] = {neg}; return v(h); }
