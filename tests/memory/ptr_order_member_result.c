// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0088 item 1c: an ordering that is an operand of == has C's order, in the requires (one object, which the code comparison asks) and in the ensures, for the callee and the caller alike
// Pre-registered from record 0088 item 1 (draft), before any run of a build with Part P: verifies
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
  bool t = less(&s.y, &s.x);
  CERASTES_CHECK(r);
  CERASTES_CHECK(!t);
  (void)!r;
  (void)!t;
}
