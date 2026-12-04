// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in a LOOP INVARIANT: over a local array at `a + 1` and `&a[1]` (the body writes below the quantified interval and the invariant still holds: the interval's cells are framed), over a parameter's owned range at `p + 1` (the body writes `p[0]`), and two quantifiers at two offsets in one invariant over a held range at an offset (`reads_range(p + 1, n)` with `p + 1` and `p + 2`)
// Pre-registered from the auditor's probes of round C-c, before any run in this file: verifies (probes a9_l_w0_ok, a9_l_ok, a9_p_ok, a9_p_frame_ok: all verified in both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int keep_below(void)
{
  int a[4] = {-1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, a + 1, 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    a[0] = -5;
    i++;
  }
  return a[0];
}

int keep_addr(void)
{
  int a[4] = {-1, 2, 3, 4};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_forall(nonneg, &a[1], 3))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i++;
  }
  return a[0];
}

int keep_param(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 1, n - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[0] = -1;
    i++;
  }
  return 0;
}

int two_offsets(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p + 1, n) && 3 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n))
    CERASTES_ENSURES(r, cerastes_reads_range(p + 1, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 1, n) && cerastes_forall(nonneg, p + 2, n - 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  (void)p;
  return 0;
}
