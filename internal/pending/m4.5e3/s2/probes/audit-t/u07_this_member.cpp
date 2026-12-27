#include <cerastes.h>
#include <stddef.h>
struct P { int x; int y; };
CERASTES_PURE bool x_pos(int i, const P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }
struct Box {
  P *items; int n;
  int first() const
      CERASTES_REQUIRES(cerastes_reads(*this) && cerastes_reads_range(items, n) && 1 <= n && cerastes_forall(x_pos, items, n))
      CERASTES_ENSURES(r, r > 0)
  { return items[0].y; }
};
