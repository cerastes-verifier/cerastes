// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 2 and 4 (F1b): a fill of one member over a parameter's range with a quantified invariant over that member and one that keeps the other member; the same fill over a local array of structures declared without an initializer, whose element is read after the loop; and the positives beside range_struct_loop_keep.c (whose false alarm record 0085 lifted) and loop_below_index.c (whose false alarm record 0085 item 6 lifted), each with a quantified invariant that states kept values (needed where the automatic conjuncts lose them)
// Pre-registered from record 0082 items 2 and 4 (F1b), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_is_zero(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == 0;
}

CERASTES_PURE bool y_nonneg(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y >= 0;
}

CERASTES_PURE bool x_is_index(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == k;
}

CERASTES_PURE bool y_three_at_one(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m && k == 1) || p[k].y == 3;
}

void fill_x(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n && cerastes_forall(y_nonneg, p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(x_is_zero, p, n) && cerastes_forall(y_nonneg, p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_is_zero, p, i) && cerastes_forall(y_nonneg, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

int fill_then_read(void)
    CERASTES_ENSURES(r, r == 2)
{
  struct P v[3];
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(x_is_index, v, i))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = i;
    i = i + 1;
  }
  return v[2].x;
}

int keep_range(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && p[1].y == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(y_three_at_one, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
  return p[1].y;
}

int keep_array(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[3] = {{0, 2}, {0, 4}, {0, 6}};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 3 && cerastes_forall(x_is_zero, v, 1))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].x = 5;
    i = i + 1;
  }
  CERASTES_CHECK(v[0].x == 0);
  return i + v[0].y * 0;
}
