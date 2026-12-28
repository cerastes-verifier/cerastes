// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 2 and 3 (F1a): p[i + 1].x and p[i - 1].x beside p[i].x: two slot classes with one member each, used by a callee and proved by a caller over a sorted array
// Pre-registered from record 0082 items 2 and 3 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool up_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n - 1) || p[i].x <= p[i + 1].x;
}

CERASTES_PURE bool down_at(int i, const struct P *p, int n)
{
  return !(1 <= i && i < n) || p[i - 1].x <= p[i].x;
}

int ordered(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(up_at, p, n) && cerastes_forall(down_at, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)n;
  return p[0].x <= p[1].x;
}

int caller(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct P v[3] = {{1, 0}, {2, 0}, {2, 0}};
  return ordered(v, 3);
}
