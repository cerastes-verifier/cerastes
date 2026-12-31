// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 8 (a): a quantifier on the right of `||` in a `check`; flips negative/forall_reject_or_right_check.c (the plan's "Flips")
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int any_guard(int c)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, 4};
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, a, 4));
  (void)a[0];
  (void)c;
  return 0;
}

int guard_holds(int c)
    CERASTES_REQUIRES(c > 0)
    CERASTES_ENSURES(r, r == 0)
{
  int a[4] = {1, 2, 3, -4};
  CERASTES_CHECK(c > 0 || cerastes_forall(nonneg, a, 4));
  (void)a[0];
  (void)c;
  return 0;
}
