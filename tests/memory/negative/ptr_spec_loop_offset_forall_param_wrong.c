// expect: error invariant-preserved @ L20
// expect: error invariant-preserved @ L34
// expect: error invariant-entry @ L48
// mode: c23, c++20
// twin: tests/memory/ptr_spec_loop_offset_forall.c
// Pins: 0065 item 10 (audit round C-c, T2): a quantifier at an offset in a loop invariant over a parameter's owned range: the body writes a negative at `p[1]`, the first cell of the interval (invariant-preserved), the body writes a negative at `p[n - 1]`, its last cell (invariant-preserved), and the contract states the fact for `p + 2` only while the invariant says `p + 1` (invariant-entry: element 1 is not covered)
// Pre-registered from the auditor's probes of round C-c, before any run in this file: the rows of probes a9_p_w1, a9_p_wlast and a9_p_nofact (one error each, both modes)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int param_first(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 1, n - 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[1] = -1;
    i++;
  }
  return 0;
}

int param_last(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 1, n - 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[n - 1] = -1;
    i++;
  }
  return 0;
}

int no_fact(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && 3 <= n && n <= 100 && cerastes_forall(nonneg, p + 2, n - 2))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(nonneg, p + 1, n - 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i++;
  }
  return 0;
}
