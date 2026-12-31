// expect: error out-of-bounds @ L18
// mode: c23, c++20
// twin: tests/memory/forall_arm_check.c
// Pins: record 0086 item 8: the arm's quantifier reads outside the array
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int then_arm(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(c > 0 ? cerastes_forall(nonneg, a, 5) : 1);
  (void)a[0];
  (void)c;
  return 0;
}

int else_arm(int c)
    CERASTES_REQUIRES(c > 0)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, -4};
  CERASTES_CHECK(c > 0 ? 1 : cerastes_forall(nonneg, a, 4));
  (void)a[0];
  (void)c;
  return 0;
}
