#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
struct q;
typedef int v_fn(unop_fn **t, struct q *o) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] == inc && cerastes_live(o)) CERASTES_ENSURES(cerastes_reads_range(t, 1));
struct q { v_fn *cb; };
static int other(int x) { return 0; }
int use(struct q *o) CERASTES_REQUIRES(cerastes_reads(*o) && o->cb != NULL) CERASTES_ENSURES(cerastes_reads(*o)) { unop_fn *h[1] = {other}; return o->cb(h, o); }
