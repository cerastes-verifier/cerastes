#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
CERASTES_PURE bool all_set(int i, unop_fn *const *t, int n) { return !(0 <= i && i < n) || t[i] != NULL; }
typedef int v_fn(unop_fn *const *t, int n) CERASTES_REQUIRES(cerastes_reads_range(t, n) && n > 1 && cerastes_forall(all_set, t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n));
static int im(unop_fn *const *t, int n) CERASTES_REQUIRES(cerastes_reads_range(t, n) && n > 1 && cerastes_forall(all_set, t, n)) CERASTES_ENSURES(cerastes_reads_range(t, n)) { return t[1](3); }
static unop_fn *const g[2] = {inc, NULL};
int use(void) { v_fn *v = im; return v(g, 2); }
