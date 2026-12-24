#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct q; typedef int e_fn(struct q *x);
typedef int va_fn(e_fn **t, struct q *x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && cerastes_live(x)) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r == 1);
struct q { va_fn *cb; int v; };
static int im(e_fn **t, struct q *x) CERASTES_REQUIRES(cerastes_reads_range(t, 1)) CERASTES_ENSURES(r, cerastes_reads_range(t, 1) && r == 1) { return 1; }
int use(void) { struct q x = {im, 9}; e_fn *h[1] = {NULL}; int r = x.cb(h, &x); CERASTES_CHECK(r == 1); return r; }
