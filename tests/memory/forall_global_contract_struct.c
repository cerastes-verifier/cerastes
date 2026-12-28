// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 items 4 and 7 (F3): a named global array of structures as the argument of a quantifier over its members in requires and ensures: framed by owns(v) and reads(v), one family per member (`x_only` reads .x and nothing of .y), the tie of v[2].x and the keep fact of reads(v); `fill_rising` reads v[r].x, an element of the array that the binder does not index, beside v[i].x
// Pre-registered from record 0082 item 7 (F3), before the code: verifies
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].x > 0;
}

CERASTES_PURE bool x_div(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || 100 / p[i].x >= 0;
}

struct P v[3];

void fill(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(cerastes_owns(v) && cerastes_forall(x_pos, v, 3))
{
  v[0].x = 1;
  v[1].x = 2;
  v[2].x = 3;
}

int head(void)
    CERASTES_REQUIRES(cerastes_reads(v) && cerastes_forall(x_pos, v, 3))
    CERASTES_ENSURES(r, cerastes_reads(v) && r > 0)
{
  return v[1].x;
}

int divided(void)
    CERASTES_REQUIRES(cerastes_reads(v) && cerastes_forall(x_pos, v, 3))
    CERASTES_REQUIRES(100 / v[2].x >= 0)
    CERASTES_ENSURES(r, cerastes_reads(v) && cerastes_forall(x_div, v, 3) && r == 1)
{
  return 1;
}

int use(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(r, cerastes_owns(v) && r > 0)
{
  fill();
  return head();
}


CERASTES_PURE bool x_ge_at(int i, const struct P *p, int n, int r)
{
  return !(0 <= i && i < n) || p[i].x >= p[r].x;
}

void fill_rising(void)
    CERASTES_REQUIRES(cerastes_owns(v))
    CERASTES_ENSURES(cerastes_owns(v) && cerastes_forall(x_ge_at, v, 3, 0))
{
  v[0].x = 1;
  v[1].x = 2;
  v[2].x = 3;
}
