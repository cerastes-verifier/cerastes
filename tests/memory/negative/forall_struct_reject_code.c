// expect: rejected cerastes-unsupported_expression @ L22
// expect: rejected cerastes-unsupported_expression @ L30
// mode: c23, c++20
// twin: tests/memory/forall_struct_two_leaves.c
// Pins: 0082 item 1 (F1a): a member read under a binder in a check and in a loop invariant stays refused (session 3 of M4.5e3 opens both)
// Pre-registered from record 0082 item 1 (F1a), before the code
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

CERASTES_PURE bool x_pos(int i, const struct P *p, int n) { return !(0 <= i && i < n) || p[i].x > 0; }

void in_check(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 < n && cerastes_forall(x_pos, p, n))
{
  (void)p;
  (void)n;
  CERASTES_CHECK(cerastes_forall(x_pos, p, n)); // <- here
}

void in_loop(const struct P *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 0 <= n && cerastes_forall(x_pos, p, n))
{
  (void)p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(x_pos, p, n)) // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
