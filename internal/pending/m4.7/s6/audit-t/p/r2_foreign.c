#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
int again(int x);
static v_fn *gp;
void set(v_fn *p) { gp = p; }
int again(int x) { unop_fn *h[1] = {again}; v_fn *v = gp; if (v != NULL) { v(h); } return x; }
