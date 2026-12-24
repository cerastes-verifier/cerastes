#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int *p_fn(void) CERASTES_ENSURES(r, cerastes_owns(*r));
struct z { int k; char c; };
struct z *where(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static struct z s; return &s; }
typedef int *v_fn(p_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && cerastes_owns(*r));
int use(v_fn *v) CERASTES_REQUIRES(v != NULL) { p_fn *h[1] = {NULL}; struct z *b = where(); return b != NULL; }
void go(v_fn *v, p_fn **t) CERASTES_REQUIRES(v != NULL && cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(cerastes_reads_range(t, 1)) { int *a = v(t); struct z *b = where(); *a = 1; b->k = 2; CERASTES_CHECK(*a == 1); }
