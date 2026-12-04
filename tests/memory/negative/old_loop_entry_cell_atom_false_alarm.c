// expect: error permission @ L17
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, audit A4 f8, as amended): a KNOWN FALSE ALARM, fail closed, M8. `a[n]` is owned at entry through a CELL atom (`owns(*q)` with `q == a + n`), not through a range atom over `a`; the program is correct (the entry value of `a[n]` is the loop's own and nothing writes it) but the entry places are range atoms of the function's `requires` over the parameter, so the entry `permission` row ("reads the entry value of `a[k]`, which no range of the function's `requires` owns") is reported at the invariant. Record 0065 item 14's amendment: an entry read owned at entry only through a cell atom is M8. Not a soundness matter (it refuses a good program)
// Pre-registered from record 0065 item 14 and audit A4 (build/m4.5e2/s4/auditor-report-A4.md) with the il-analyst's report 7 (its C runs table: build/m4.5e2/s4/il-analyst-report-7.md), before any run in this file: one permission at the invariant line, both modes
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void f(int *a, int n, int *q)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns(*q) && q == a + n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n + 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
