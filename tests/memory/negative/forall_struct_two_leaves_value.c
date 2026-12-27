// expect: error postcondition @ L28
// mode: c23, c++20
// twin: tests/memory/forall_struct_two_leaves.c
// Pins: 0082 item 3 (F1a) twin: the callee writes the member y below the member x, so the quantified ensures over the two members fails
// Pre-registered from record 0082 item 3 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool ordered_at(int i, const struct P *p, int n)
{
  return !(0 <= i && i < n) || (0 <= p[i].x && p[i].x <= p[i].y);
}

void set_two(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n == 2)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(ordered_at, p, n))
{
  (void)n;
  p[0].x = 1;
  p[0].y = 2;
  p[1].x = 3;
  p[1].y = 2;
} // <- here
