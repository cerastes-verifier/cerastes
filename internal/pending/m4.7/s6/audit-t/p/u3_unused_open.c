#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
struct q; typedef int e_fn(struct q *x) CERASTES_REQUIRES(cerastes_owns(*x)) CERASTES_ENSURES(cerastes_owns(*x));
typedef int va_fn(e_fn **t, struct q *x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && cerastes_owns(*x)) CERASTES_ENSURES(cerastes_reads_range(t, 1) && cerastes_owns(*x));
struct q { va_fn *cb; int v; };
static int im(e_fn **t, struct q *x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && cerastes_owns(*x)) CERASTES_ENSURES(cerastes_reads_range(t, 1) && cerastes_owns(*x)) { x->v = 4; if (t[0] != NULL) { return t[0](x); } return 1; }
int use(void) { struct q x = {im, 9}; e_fn *h[1] = {NULL}; int r = x.cb(h, &x); CERASTES_CHECK(x.v == 9); return r; }
