// expect: rejected cerastes-unsupported_annotation @ L17
// mode: c23, c++20
// twin: tests/memory/forall_left_of_or.c
// Pins: record 0086 item 8: the rule is the marking: a written cast above a quantifier under `||`
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int run(int c)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(c > 0 || (bool)cerastes_forall(nonneg, a, 4));
  (void)a[0];
  return c;
}
