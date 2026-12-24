#include <cerastes.h>
#include <limits.h>
#include <stddef.h>
typedef int unop_fn(int);
static int inc(int x) { return x < INT_MAX ? x + 1 : x; }
typedef int v_fn(unop_fn *const *t, int i) CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= i && i < 2) CERASTES_ENSURES(cerastes_reads_range(t, 2));
static int dec(int x) { return x > 0 ? x - 1 : 0; }
static unop_fn *const g[2] = {inc, dec};
static int lk(unop_fn *const *t, int i) CERASTES_REQUIRES(cerastes_reads_range(t, 2) && 0 <= i && i < 2) CERASTES_ENSURES(cerastes_reads_range(t, 2)) { return t[i] == inc; }
int use(void) { v_fn *v = lk; int r = v(g, 1); CERASTES_CHECK(g[1] == dec); CERASTES_CHECK(r == 1); return r; }
