// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 and 0061 item 8 (F1a): cerastes_old of a member under the binder in an ensures: every x but the written one and every y keep their values; `cerastes_old(p[0].x)` outside a quantifier gets the fact of a quantified requires (the way out of negative/forall_struct_post_read_false_alarm.c)
// Pre-registered from record 0082 item 2 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool same_x(int i, const struct P *p, int n, int j)
{
  return !(0 <= i && i < n && i != j) || p[i].x == cerastes_old(p[i].x);
}

CERASTES_PURE bool same_y(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].y == cerastes_old(p[i].y);
}

void set_x(struct P *p, int n, int j, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= j && j < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[j].x == v && cerastes_forall(same_x, p, n, j) && cerastes_forall(same_y, p, n))
{
  (void)n;
  p[j].x = v;
}

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

void old_first(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 <= n && cerastes_forall(x_pos, p, n))
    CERASTES_ENSURES(cerastes_reads_range(p, n) && 100 / cerastes_old(p[0].x) >= 0)
{
  (void)p;
  (void)n;
}

int caller(void)
    CERASTES_ENSURES(r, r == 7)
{
  struct P a[3] = {{1, 2}, {3, 4}, {5, 6}};
  set_x(a, 3, 1, 9);
  return a[0].x + a[2].y;
}
