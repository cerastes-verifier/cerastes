#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
struct q { int v; };
typedef int va_fn(pos_fn **t, struct q *x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && cerastes_owns(*x)) CERASTES_ENSURES(cerastes_reads_range(t, 1) && cerastes_owns(*x));
int use(void) { return 0; }
