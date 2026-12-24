#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1));
static void clr(unop_fn **t) CERASTES_REQUIRES(cerastes_owns_range(t, 1)) CERASTES_ENSURES(cerastes_owns_range(t, 1)) { t[0] = NULL; }
int run(int x) { static unop_fn *tab[1] = {inc}; if (tab[0] != NULL) { v_fn *v = clr; v(tab); return tab[0](x); } return 0; }
