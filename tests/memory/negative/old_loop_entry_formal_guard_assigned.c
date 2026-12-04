// expect: error permission @ L19
// mode: c23, c++20
// twin: tests/memory/old_loop_entry_formal_guard.c
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: the twin of old_loop_entry_formal_guard.c with `flag = 1;` before the loop: the quantifier's guard `flag != 0` now holds in the loop, but at entry the atom's guard was over the entry value of `flag` (possibly 0: the atom owns the range only when the entry flag is nonzero): the entry `permission` row at the invariant (a regression reading the body's `flag` would take the atom as held)
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: one diagnostic at the marked line, both modes
#include <cerastes.h>

CERASTES_PURE bool oldg(int k, const int *a, int n, int flag)
{
  return !(flag != 0 && 0 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* a guarded range atom: the entry place's guard is over the FORMAL flag (its entry value) */
void f(int *a, int n, int flag)
    CERASTES_REQUIRES(n >= 0 && n < 1000 && (flag == 0 || cerastes_owns_range(a, n)))
{
  flag = 1;
  int i = flag - 1;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldg, a, n, flag))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
