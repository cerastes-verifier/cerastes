// audit C-d item 3; expected: R
#include <cerastes.h>
struct P { int x; int y; };
CERASTES_PURE int cnt(const struct P *a, int n) CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n) { return a[0].x; }
int f(void) { struct P v[2] = {{1, 2}, {3, 4}}; CERASTES_CHECK(cnt(v, 2) == 1); return v[0].x; }
