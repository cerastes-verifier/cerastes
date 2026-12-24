#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static unop_fn **kept;
static void im(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1)) { kept = t; }
int use(void) { unop_fn *h[1] = {inc}; v_fn *v = im; v(h); return 0; }
