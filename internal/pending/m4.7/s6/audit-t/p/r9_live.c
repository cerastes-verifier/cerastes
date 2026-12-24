#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_live(t));
static v_fn *gp; void keep(v_fn *p) { gp = p; }
int again(int x) { unop_fn *h[1] = {again}; v_fn *v = gp; return v != NULL ? v(h) : 0; }
