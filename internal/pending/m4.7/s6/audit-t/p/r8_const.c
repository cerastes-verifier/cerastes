#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int v_fn(unop_fn *const *t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static v_fn *gp; void keep(v_fn *p) { gp = p; }
int again(int x);
static unop_fn *const g[1] = {again};
int again(int x) { v_fn *v = gp; return v != NULL ? v(g) : 0; }
