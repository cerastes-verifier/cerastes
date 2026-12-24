#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
struct o { void (*cb)(pos_fn *t[]); };
void go(struct o *o) CERASTES_REQUIRES(cerastes_reads(*o) && o->cb != NULL) CERASTES_ENSURES(cerastes_reads(*o)) { unop_fn *h[1] = {inc}; o->cb(h); }
