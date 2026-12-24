#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
int *where(void) CERASTES_ENSURES(r, cerastes_owns(*r)) { static int s = 0; return &s; }
typedef int *v_fn(int *t) CERASTES_REQUIRES(cerastes_reads(*t)) CERASTES_ENSURES(r, cerastes_reads(*t) && cerastes_owns(*r));
int go(v_fn *v, int *t) CERASTES_REQUIRES(v != NULL && cerastes_reads(*t)) CERASTES_ENSURES(cerastes_reads(*t)) { int *a = v(t); return a != NULL; }
