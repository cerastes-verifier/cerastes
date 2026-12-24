#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
int counter(int x) { static int n = 0; int old = n; n = x; return old; }
void go(v_fn *v) CERASTES_REQUIRES(v != NULL)
{ unop_fn *h[1] = {counter}; int a = counter(5); v(h); int b = counter(5); CERASTES_CHECK(b == 5); }
