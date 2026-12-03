// expect: error out-of-bounds @ L18
// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_arith_struct_elem.c
// Pins: 0065 items 2 and 3: (p + i)->x with i == n under owns_range(p, n) is the element one past the end: out-of-bounds (the permission row fails as well at the same line, as for p[i].x: the first run, question 160)
// Pre-registered from record 0065 items 2 and 3, before any run
#include <cerastes.h>

struct P {
  int x;
  int y;
};

int past_x(struct P *p, int n, int i)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 < n && 0 <= i && i <= n)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  return (p + i)->x;  // <- here
}
