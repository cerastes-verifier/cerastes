// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: a guarded range atom `flag == 0 || owns_range(a, n)` (the range is owned when the entry flag is nonzero); the quantifier's own guard is `flag != 0`, so the entry read happens only when the atom owns the range: verifies. The twin assigns `flag = 1` first: negative/old_loop_entry_formal_guard_assigned.c
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool oldg(int k, const int *a, int n, int flag)
{
  return !(flag != 0 && 0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* a guarded range atom: the entry place's guard is over the FORMAL flag (its entry value) */
void f([[maybe_unused]] int *a, int n, int flag)
    CERASTES_REQUIRES(n >= 0 && n < 1000 && (flag == 0 || cerastes_owns_range(a, n)))
{
  int i = flag - flag;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldg, a, n, flag))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
