#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int pos_fn(int x) CERASTES_REQUIRES(0 <= x);
static int pos(int x) CERASTES_REQUIRES(0 <= x) { return x / 2; }
typedef pos_fn *slot; typedef unop_fn *slot;
typedef int va_fn(slot *t, int x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(cerastes_reads_range(t, 1));
static int lk(slot *t, int x) CERASTES_REQUIRES(cerastes_reads_range(t, 1) && t[0] != NULL) CERASTES_ENSURES(cerastes_reads_range(t, 1)) { return t[0](x); }
int use(void) { unop_fn *h[1] = {inc}; va_fn *a = lk; return a(h, -1); }
