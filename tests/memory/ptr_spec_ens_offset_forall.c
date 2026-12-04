// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in an `ensures`: the callee states a fact about `p + 1` (`reads_range` kept, the fact restated, and a read `p[1] + 1 <= 100` that follows from it), a body that writes OUTSIDE the quantified interval (`p[0]`) keeps the fact, and a caller learns the fact through a bodiless declaration (`fill` ensures `forall(gt0, p + 1, n - 1)`: the caller's cells 1 and 2 are positive, whatever cell 0 is)
// Pre-registered from the auditor's probe a7_wf of round C-c, before any run in this file: verifies (its functions k_ok, k_owns_keep and use_fill: verified in both modes, with the overflow rows of its other functions left out)
#include <cerastes.h>

CERASTES_PURE bool lt100(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] < 100;
}

CERASTES_PURE bool gt0(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int restated(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && cerastes_forall(lt100, p + 1, n - 1) && p[1] + 1 <= 100)
{
  (void)p;
  (void)n;
  return 0;
}

int write_outside(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(lt100, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_forall(lt100, p + 1, n - 1))
{
  (void)n;
  p[0] = 2147483647;
  return 0;
}

void fill(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 2 <= n && n <= 100)
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(gt0, p + 1, n - 1));

int use_fill(void)
{
  int a[3] = {0, 0, 0};
  fill(a, 3);
  CERASTES_CHECK(a[1] > 0);
  CERASTES_CHECK(a[2] > 0);
  return a[0];
}
