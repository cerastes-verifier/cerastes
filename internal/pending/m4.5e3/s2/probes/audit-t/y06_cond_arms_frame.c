#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool le2(int i, const struct P *a, const struct P *b, int n) { return !(0 <= i && i < n) || a[i].x <= b[i].x; }
CERASTES_PURE bool pick(int i, const struct P *p, int n, int k) { return !(0 <= i && i < n) || (k != 0 ? p[i].x : p[i].y) > 0; }

void f(const struct P *p, int n, int k)
    CERASTES_REQUIRES(cerastes_reads(p->x) && n == 1 && cerastes_forall(pick, p, n, k))
{ (void)n; (void)p; (void)k; }
