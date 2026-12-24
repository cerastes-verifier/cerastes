#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
int *where(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static int s = 0; return &s; }
typedef int *v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && cerastes_owns(*r));
int go(v_fn *v, unop_fn **t) CERASTES_REQUIRES(v != NULL && cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1)) { int *a = v(t); return a != NULL; }
