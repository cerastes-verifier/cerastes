// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: `a[n]` is owned at entry through ANOTHER parameter's range atom (`owns_range(b, 1) && b == a + n`), and `cerastes_forall(same, a, n + 1)` says it is unchanged: nothing in the loop writes it: verifies. The twin writes it through `b`: negative/old_loop_entry_second_atom_write.c
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

/* a[n] is owned at entry through b's range atom */
void f([[maybe_unused]] int *a, int n, [[maybe_unused]] int *b)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0 && n < 1000 && cerastes_owns_range(b, 1) && b == a + n)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n + 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
