#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool ordered_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y); }
CERASTES_PURE bool le_at(int i, const struct P *p, const struct P *q, int n) { return !(0 <= i && i < n) || p[i].x <= q[i].y; }
void two(const struct P *p, const struct P *q, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && cerastes_forall(le_at, p, q, n))
  CERASTES_ENSURES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ (void)n; (void)p; (void)q; }
CERASTES_PURE bool one_at(int i, const struct P *p, int n) { return !(0 <= i && i < n) || (p[i].x == 1 && p[i].y == 60); }
int hold_bad(const struct P *p, const struct P *q, int n)
  CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && 2 < n && cerastes_forall(ordered_at, p, n))
  CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n))
{ two(p, q, 3); return p[1].x; } // F
