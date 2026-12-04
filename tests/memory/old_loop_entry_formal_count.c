// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: the function assigns the count `n = n + 1` before the loop, and the invariant's quantifier names the entry count `m`: the entry place is the requires' `owns_range(a, n)` over the entry value of `n`, so it holds. The twin names the assigned `n`: negative/old_loop_entry_formal_count_assigned.c
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool oldeq(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* the function assigns n: the entry place's count is the entry value of n */
void f([[maybe_unused]] int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000)
{
  int m = n;
  n = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(oldeq, a, m))
  CERASTES_DECREASES(m - i)
  while (i < m) {
    i = i + 1;
  }
}
