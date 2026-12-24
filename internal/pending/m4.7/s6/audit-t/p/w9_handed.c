#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int *p_fn(void) CERASTES_ENSURES(r, cerastes_owns(*r));
int *where(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static int s = 0; return &s; }
typedef int *v_fn(p_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && cerastes_owns(*r));
static int *im(p_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && cerastes_owns(*r)) { return t[0](); }
int use(void) { p_fn *h[1] = {where}; v_fn *v = im; int *a = v(h); int *b = where(); *a = 1; *b = 2; CERASTES_CHECK(*a == 1); return 0; }
