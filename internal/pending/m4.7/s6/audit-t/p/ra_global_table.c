#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
unop_fn *gt[1];
typedef int v_fn(int x) CERASTES_REQUIRES(cerastes_reads(gt)) CERASTES_ENSURES(cerastes_reads(gt));
typedef int w_fn(v_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static w_fn *gp; void keep(w_fn *p) { gp = p; }
int again(int x) { v_fn *h[1] = {NULL}; w_fn *v = gp; return v != NULL ? v(h) : 0; }
int use(void) { unop_fn *k = again; return k(1); }
