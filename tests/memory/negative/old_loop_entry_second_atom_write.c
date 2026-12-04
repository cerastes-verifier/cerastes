// expect: error invariant-preserved @ L18
// mode: c23, c++20
// twin: tests/memory/old_loop_entry_second_atom.c
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: the twin of old_loop_entry_second_atom.c whose loop writes `b[0] = 7` (the cell `a[n]`, owned through `b`'s atom): the entry value of `a[n]` is held, so the invariant `a[k] == cerastes_old(a[k])` at `k = n` is not preserved: `invariant-preserved` at the invariant
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: one diagnostic at the marked line, both modes
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

/* a[n] is owned at entry through b's range atom */
void f(int *a, int n, int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns_range(b, 1) && b == a + n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n + 1))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    b[0] = 7;
    i = i + 1;
  }
}
