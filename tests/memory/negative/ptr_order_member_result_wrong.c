// expect: error check @ L24
// mode: c23, c++20
// twin: tests/memory/ptr_order_member_result.c
// Pins: 0088 item 1c: the caller gets C's order back from the ensures
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: one check error
#include <cerastes.h>

struct S {
  int x;
  int y;
};

bool less(int *p, int *q)
    CERASTES_REQUIRES(cerastes_live(p) && cerastes_live(q) && ((p <= q) == 1 || (q <= p) == 1))
    CERASTES_ENSURES(r, cerastes_live(p) && cerastes_live(q) && r == (p < q))
{
  return p < q;
}

void callers(void)
{
  struct S s = {1, 2};
  bool r = less(&s.x, &s.y);
  CERASTES_CHECK(!r);  // <- here
  (void)!r;
}
