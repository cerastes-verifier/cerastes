// expect: error permission @ L18
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (A4 amendment; audit A4, frame/f11_load.c V=0): a KNOWN FALSE ALARM, fail closed, M8. `a[n]` is owned at entry through a LOADED place (`owns(*pp) && owns(**pp) && *pp == a + n`), not through a range atom over `a`; the program is correct (nothing writes `a[n]`) but the entry places are range atoms of the `requires` over the parameter, so the entry `permission` row is reported at the invariant. An entry read owned at entry only through a loaded place is M8 (item 14's amendment). Not a soundness matter (it refuses a good program)
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: one permission at the invariant line, both modes
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

/* a[n] is owned at entry through the loaded pointer *pp */
void f(int *a, int n, int **pp)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns(*pp) && cerastes_owns(**pp) && *pp == a + n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n + 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
