#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int nn_fn(int x) CERASTES_ENSURES(r, r >= 0);
static int five(int x) CERASTES_ENSURES(r, r >= 0) { return 5; }
typedef int v_fn(nn_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r >= 0);
static int im(nn_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r >= 0) { return t[0](1); }
int use(void) { nn_fn *h[1] = {five}; v_fn *v = im; int r = v(h); CERASTES_CHECK(r >= 0); CERASTES_CHECK(r == 5); return r; }
