// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 2: p + i over a pointer to a two-leaf structure: (v + 1)->x on a named array, (p + i)->x and (p + i)->y = 9 under owns_range(p, n)
// Pre-registered from record 0065 items 2 and 3, before any run: verifies
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int second_x(void)
    CERASTES_ENSURES(r, r == 3)
{
  struct P v[3] = {{1, 2}, {3, 4}, {5, 6}};
  return (v + 1)->x;
}

int param_x(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == p[i].x)
{
  (void)n;
  return (p + i)->x;
}

void write_y(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= i && i < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[i].y == 9)
{
  (void)n;
  (p + i)->y = 9;
}
