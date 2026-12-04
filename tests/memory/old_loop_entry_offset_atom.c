// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: the requires' range atom is at an offset (`owns_range(a + 1, n)`: the slots a[1 .. n + 1)) and the quantifier reads exactly those (`1 <= k < n + 1`): verifies. The twin starts at 0: negative/old_loop_entry_offset_atom_from_zero.c
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool oldeq(int k, const int *a, int n)
{
  return !(1 <= k && k < n) || cerastes_old(a[k]) == cerastes_old(a[k]);
}

/* the requires range atom is at an offset: a[1 .. 1 + n) */
void f([[maybe_unused]] int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a + 1, n) && n >= 0 && n < 1000)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(oldeq, a, n + 1))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
