// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1a): member reads under a quantifier that the binder does not index: p[r].x (r the result) and p->x
// Pre-registered from record 0082 item 2 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool le_at(int i, const struct P *p, int n, int r)
{
  return !(0 <= i && i < n) || p[i].x <= p[r].x;
}

CERASTES_PURE bool le_first(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x <= p->x;
}

int pick_max2(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && 0 <= r && r < n && cerastes_forall(le_at, p, n, r))
{
  (void)n;
  return p[0].x >= p[1].x ? 0 : 1;
}

int below_first(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n == 2 && cerastes_forall(le_first, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[1].x <= p[0].x;
}
