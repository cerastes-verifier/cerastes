#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int v_fn(unop_fn **t, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n));
int ext_run(unop_fn **t, int n) CERASTES_REQUIRES(n > 0 && cerastes_reads_range(t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n));
int again(int x) { unop_fn *h[2] = {again, inc}; v_fn *v = ext_run; return v(h, 2); }
