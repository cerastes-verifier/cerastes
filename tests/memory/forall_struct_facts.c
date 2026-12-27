// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 4 and 5 (F1a): the slot tie (a fact about p[0].x divides by p[0].x), fact (d) from a cell atom (reads(p->y) keeps y across a clause over p), fact (c) between two formals of one structure type on one block, a must_init parameter read through a member under the binder in an ensures; fact (d) of a leaf over a range with a base offset (`reads_range(p + 1, n - 1)`)
// Pre-registered from record 0082 items 4 and 5 (F1a), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool first_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n && i == 0) || p[i].x > 0;
}

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

CERASTES_PURE bool y_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].y > 0;
}

CERASTES_PURE bool x_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].x >= 0; }
CERASTES_PURE bool y_div(int i, const struct P *p, int n) { return !(0 <= i && i < n) || 100 / p[i].y >= 0; }

CERASTES_PURE bool x_zero(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x == 0;
}

int slot_first(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(first_pos, p, n))
    CERASTES_REQUIRES(100 / p[0].x >= 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == 1)
{
  (void)p;
  (void)n;
  return 1;
}

void keep_y(struct P *p)
    CERASTES_REQUIRES(cerastes_owns(p->x) && cerastes_reads(p->y) && cerastes_forall(y_pos, p, 1))
    CERASTES_REQUIRES(100 / p->y >= 0)
    CERASTES_ENSURES(cerastes_owns(p->x) && cerastes_reads(p->y) && cerastes_forall(y_div, p, 1))
{
  p->x = 0;
}

int same_block(const struct P *p, const struct P *q, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && q == p && 1 <= n && cerastes_forall(x_pos, q, n))
    CERASTES_REQUIRES(cerastes_forall(x_div, p, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_reads_range(q, n) && r == 1)
{
  (void)p;
  (void)q;
  (void)n;
  return 1;
}

int caller_same(void)
    CERASTES_ENSURES(r, r == 1)
{
  struct P v[2] = {{1, 0}, {2, 0}};
  return same_block(v, v, 2);
}

void zero_x(struct P *p CERASTES_MUST_INIT)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_forall(x_zero, p, 2))
{
  p[0].x = 0;
  p[0].y = 0;
  p[1].x = 0;
  p[1].y = 0;
}

int caller_zero(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P a[2] = {{1, 2}, {3, 4}};
  zero_x(a);
  return a[1].x;
}

void keep_tail(const struct P *p, int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(p + 1, n - 1) && cerastes_forall(x_pos, p + 1, n - 1))
    CERASTES_ENSURES(cerastes_reads_range(p + 1, n - 1) && cerastes_forall(x_div, p + 1, n - 1))
{
  (void)p;
  (void)n;
}
