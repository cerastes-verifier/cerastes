// expect: rejected cerastes-unsupported_expression @ L17
// expect: rejected cerastes-unsupported_expression @ L22
// mode: c23, c++20
// twin: tests/memory/forall_struct_old_loop.c
// Pins: 0082 item 9 (A2), record 0065 item 14: cerastes_old in a quantified loop invariant reads through a pointer parameter that the function never assigns and whose range its requires owns: a parameter the function assigns and a local array stay refused
// Pre-registered from record 0082 item 9 and record 0065 item 14, before the code: rejected
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool kept_y(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].y == cerastes_old(p[k].y);  // <- here
}

CERASTES_PURE bool kept_x(int k, const struct P *p, int m)
{
  return !(0 <= k && k < m) || p[k].x == cerastes_old(p[k].x);  // <- here
}

void assigned(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 0 <= n)
{
  p = p + 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(kept_y, p, n))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
}

int local(void)
    CERASTES_ENSURES(r, r == 0)
{
  struct P v[3] = {{0, 0}, {0, 0}, {0, 0}};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(kept_x, v, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v[i].y = 0;
    i = i + 1;
  }
  return v[0].x;
}
