#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int v_fn(unop_fn **t);
static int lk(unop_fn **t) { return t[0] != NULL; }
int use(void) { unop_fn *h[2] = {inc, inc}; v_fn *v = lk; return v(h); }
