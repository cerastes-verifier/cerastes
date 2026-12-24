#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef void v_fn(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static unop_fn *kept;
static void look(unop_fn **t) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(cerastes_reads_range(t, 1)) { if (t[0] != NULL) { int y = t[0](3); } }
static int counter(int x) { static int n = 0; n = n < 100 ? n + 1 : n; int now = n; if (x == 7) { unop_fn *h[1] = {inc}; v_fn *v = look; v(h); CERASTES_CHECK(now == n); } return n; }
int use(void) { return counter(7); }
