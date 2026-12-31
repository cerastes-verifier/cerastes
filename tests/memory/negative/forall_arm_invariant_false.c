// expect: error invariant-preserved @ L19
// mode: c23, c++20
// twin: tests/memory/forall_arm_invariant.c
// Pins: record 0086 item 8: the arm's clause is false for an element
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
  int a[4] = {1, -2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && (c > 0 ? cerastes_forall(nonneg, a, i) : 1))
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    i = i + 1;
  }
  (void)a[0];
  (void)c;
  return 0;
}
