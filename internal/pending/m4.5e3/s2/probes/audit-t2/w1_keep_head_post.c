#include <cerastes.h>
#include <stddef.h>
struct P {
  int x;
  int y;
};
CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
void keep_head(const struct P *p, struct P *q, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(p + 1, n - 1) && cerastes_owns_range(q, 1) && q == p && cerastes_forall(x_pos, q, 1) && cerastes_forall(x_pos, p + 1, n - 1))
    CERASTES_ENSURES(cerastes_reads_range(p + 1, n - 1) && cerastes_owns_range(q, 1) && cerastes_forall(x_pos, p + 1, n - 1) && cerastes_forall(x_div, q, 1)) // <- here
{
  (void)p;
  (void)n;
  q[0].x = 0;
}
