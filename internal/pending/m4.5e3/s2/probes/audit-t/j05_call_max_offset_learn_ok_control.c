#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool le_first(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x <= p->x; }
CERASTES_PURE bool le_at(int i, const struct P *p, int n, int r) { return !(0 <= i && i < n) || p[i].x <= p[r].x; }
CERASTES_PURE bool up(int i, const struct P *p, int n) { return !(1 <= i && i < n) || p[i - 1].x <= p[i].x; }
int need_first(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(le_first, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1);
int max_at(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r));
int need_up(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(up, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1);

int caller(void) CERASTES_ENSURES(r, r == 1)
{ struct P a[3] = {{9, 0}, {3, 0}, {5, 0}}; int m = max_at(a + 1, 2); return a[1].x <= a[m + 1].x && a[2].x <= a[m + 1].x; }
