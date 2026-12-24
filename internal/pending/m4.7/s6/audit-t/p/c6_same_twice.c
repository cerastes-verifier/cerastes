#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **a, unop_fn **b) CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b)) CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b));
static void clr(unop_fn **a, unop_fn **b) CERASTES_REQUIRES(cerastes_owns(*a) && cerastes_owns(*b)) CERASTES_ENSURES(cerastes_owns(*a) && cerastes_owns(*b)) { *a = NULL; *b = inc; CERASTES_CHECK(*a == NULL); }
int use(void) { unop_fn *h = inc; v_fn *v = clr; v(&h, &h); return 0; }
