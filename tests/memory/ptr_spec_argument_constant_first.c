// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (as built, question 539, audit round C-c's note N3): the offset of a quantifier's or an application's pointer argument may be written with the constant FIRST, `1 + p` and `1 + a`: the encoder builds the node of `p + 1` for both spellings. A quantifier in a `requires` (`forall(nonneg, 1 + p, n - 1)`) with a caller that states the shifted fact over a local array, and an application in a `check` (`first(1 + a, 3)`), with the value the callee returns. (An atom's base keeps rejecting `k + p`: item 1.) The twin is negative/ptr_spec_argument_constant_first_wrong.c
// Pre-registered from record 0065 item 10 "As built" (question 539) before any run: verified in both modes. Repaired after question 543 (the check applied `firstnn`, a callee with a quantified clause, at `1 + a`; that application is now rejected, negative/ptr_spec_reject_apply_quantified_callee.c): the callee is `first`, without a quantified clause; the quantifier in `second`'s requires is unchanged
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int first(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && 1 <= n)
{
  return a[0];
}

int second(const int *p, [[maybe_unused]] int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 2 <= n && cerastes_forall(nonneg, 1 + p, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  return p[1];
}

int use_second(void)
{
  int a[3] = {-5, 2, 3};
  return second(a, 3);
}

int in_check(void)
{
  int a[4] = {-1, 2, 3, 4};
  CERASTES_CHECK(first(1 + a, 3) == 2);
  return a[0];
}
