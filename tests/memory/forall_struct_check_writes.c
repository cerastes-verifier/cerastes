// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 2 and 4 (F1b), 0061 item 10: a check over members after writes: a local array of structures, a parameter's range and a global array, over two members, and a guard that reads a member when both members are written
// Pre-registered from record 0082 items 2 and 4 (F1b), before the code: verifies; its first run reported a false `out-of-bounds` in `guarded_check` (the range guard of a `check` row went with the member guard, `||` grouping to the left), repaired in this session before it landed
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct I {
  bool used;
  int v;
};

CERASTES_PURE bool x_le_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= p[k].y;
}

CERASTES_PURE bool used_nonneg(int k, const struct I *p, int m)
{
  return !(0 <= k && k < m) || !p[k].used || p[k].v >= 0;
}

struct P g[2];

int local_check(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[3];
  v[0].x = 0;
  v[0].y = 1;
  v[1].x = 1;
  v[1].y = 2;
  v[2].x = 2;
  v[2].y = 2;
  CERASTES_CHECK(cerastes_forall(x_le_y, v, 3));
  CERASTES_CHECK(v[1].x <= v[1].y);
  return v[0].x;
}

int guarded_check(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct I v[2];
  v[0].used = true;
  v[0].v = 1;
  v[1].used = false;
  v[1].v = -1;
  CERASTES_CHECK(cerastes_forall(used_nonneg, v, 2));
  return v[1].used ? 1 : 0;
}

void range_check(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2))
{
  p[0].x = 1;
  p[0].y = 2;
  p[1].x = 3;
  p[1].y = 3;
  CERASTES_CHECK(cerastes_forall(x_le_y, p, 2));
}

void global_check(void)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g))
{
  g[0].x = 0;
  g[0].y = 0;
  g[1].x = 0;
  g[1].y = 1;
  CERASTES_CHECK(cerastes_forall(x_le_y, g, 2));
}
