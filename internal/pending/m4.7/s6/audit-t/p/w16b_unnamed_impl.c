#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
struct o { void (*cb)(pos_fn *t[]); };
static void lk(unop_fn **t) { }
void go(struct o *o) CERASTES_REQUIRES(cerastes_owns(*o)) CERASTES_ENSURES(cerastes_owns(*o)) { o->cb = lk; }
