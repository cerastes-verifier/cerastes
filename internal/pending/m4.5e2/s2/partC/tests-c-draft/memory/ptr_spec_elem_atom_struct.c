// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 9 (record 0064 item 7): for a pointer to structures the element atom is a range over ONE structure: the whole element `p[i]` is owned, members are read and written through it (`owns(p[i].x)` of ONE member is rejected, M8: its own pin)
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int get_x(struct P *p, int i)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(r, cerastes_owns(p[i]) && r == p[i].x)
{
  return p[i].x;
}

void set_y(struct P *p, int i, int v)
    CERASTES_REQUIRES(cerastes_owns(p[i]) && 0 <= i)
    CERASTES_ENSURES(cerastes_owns(p[i]) && p[i].y == v)
{
  p[i].y = v;
}

int use(struct P *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 2 <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(q, n))
{
  (void)n;
  set_y(q, 1, 9);
  return get_x(q, 1);
}
