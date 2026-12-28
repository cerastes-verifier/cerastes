// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0082 item 2 (F1b): a check over members takes the pointer arguments a scalar quantifier takes: a heap structure (a counted allocation of structures is refused at the malloc, so one element) and a local alias q = p of a parameter's range
// Pre-registered from record 0082 item 2 and 0061 item 3, before the code: verifies
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_le_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x <= p[k].y;
}

int on_heap(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) {
    return -1;
  }
  h->x = 1;
  h->y = 2;
  CERASTES_CHECK(cerastes_forall(x_le_y, h, 1));
  int v = h->x;
  free(h);
  return v - v;
}

int by_alias(struct P *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, 2))
{
  p[0].x = 0;
  p[0].y = 1;
  p[1].x = 1;
  p[1].y = 1;
  struct P *q = p;
  CERASTES_CHECK(cerastes_forall(x_le_y, q, 2));
  return q[0].x - q[0].x;
}
