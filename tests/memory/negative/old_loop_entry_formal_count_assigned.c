// expect: error permission @ L20
// mode: c23, c++20
// twin: tests/memory/old_loop_entry_formal_count.c
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: the twin of old_loop_entry_formal_count.c whose quantifier names the ASSIGNED `n` (entry value + 1): it reads the entry value of `a[n_entry]`, one past the entry place: the entry `permission` row at the invariant (a regression that read the body's copy of `n` would see a place of the new count and verify, or fail in Silicon with exit 3)
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: one diagnostic at the marked line, both modes
#include <cerastes.h>

CERASTES_PURE bool oldeq(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* the function assigns n: the entry place's count is the entry value of n */
void f(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000)
{
  int m = n;
  n = n + 1;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= m && cerastes_forall(oldeq, a, n))  // <- here
  CERASTES_DECREASES(m - i)
  while (i < m) {
    i = i + 1;
  }
}
