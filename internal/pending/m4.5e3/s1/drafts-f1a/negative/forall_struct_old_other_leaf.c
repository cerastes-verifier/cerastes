// expect: error postcondition @ L26
// mode: c23, c++20
// twin: tests/memory/forall_struct_old.c
// Pins: 0082 item 2 and 0061 item 8 (F1a) twin: the body also writes the y of the first element, so the clause that keeps every y fails
// Pre-registered from record 0082 item 2 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool same_y(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || p[i].y == cerastes_old(p[i].y);
}

void set_x(struct P *p, int n, int j, int v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= j && j < n)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && p[j].x == v && cerastes_forall(same_y, p, n))
{
  (void)n;
  p[j].x = v;
  p[0].y = 0;
} // <- here
