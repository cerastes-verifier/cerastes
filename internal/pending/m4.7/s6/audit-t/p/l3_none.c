#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
int *where(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static int s = 0; return &s; }
typedef int *v_fn(int k) CERASTES_ENSURES(r, cerastes_owns(*r));
int go(v_fn *v) CERASTES_REQUIRES(v != NULL) { int *a = v(1); return a != NULL; }
