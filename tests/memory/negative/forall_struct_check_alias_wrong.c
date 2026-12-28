// expect: error uninitialized @ L34
// expect: error permission @ L49
// mode: c23, c++20
// twin: tests/memory/forall_struct_check_alias.c
// Pins: 0082 item 2 (F1b): `on_heap` leaves the second member of the heap structure unwritten, under a claim that holds whatever it is, so the flag row is the one reason; `by_alias` names one element more than the range the function holds through q = p (the marked row), one error each
// Pre-registered from record 0061 item 10 and record 0082 item 4, before the code; corrected after its first run (question 160, program only): the claim of `on_heap` could fail on the unwritten member too, so it got a second error (`check`); `x_le_y_or_one` holds whatever `y` is, and the flag row is the one reason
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

CERASTES_PURE bool x_le_y_or_one(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || (p[k].x <= p[k].y || p[k].x == 1);
}

int on_heap(void)
    CERASTES_ENSURES(r, r == 0 || r == -1)
{
  struct P *h = (struct P *)malloc(sizeof(struct P));
  if (h == NULL) {
    return -1;
  }
  h->x = 1;
  CERASTES_CHECK(cerastes_forall(x_le_y_or_one, h, 1));  // <- here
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
  CERASTES_CHECK(cerastes_forall(x_le_y, q, 3));  // <- here
  return q[0].x - q[0].x;
}
