#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int mid_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
typedef void top_fn(mid_fn **m) CERASTES_REQUIRES(cerastes_reads_range(m, 1)) CERASTES_ENSURES(cerastes_reads_range(m, 1));
static top_fn *gp;
void keep(top_fn *p) { gp = p; }
int again(int x) { mid_fn *h[1] = {NULL}; top_fn *v = gp; if (v != NULL) { v(h); } return x; }
int use(int x) { unop_fn *k = again; return k(x); }
