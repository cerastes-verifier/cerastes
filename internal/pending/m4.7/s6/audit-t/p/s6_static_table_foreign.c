#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
int run(v_fn *v, int x) { static unop_fn *tab[1] = {inc}; if (v != NULL && tab[0] != NULL) { v(tab); return tab[0](x); } tab[0] = NULL; return 0; }
