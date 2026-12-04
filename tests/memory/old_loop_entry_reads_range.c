// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 14 (A4 amendment; audit re-read A4r, should-fix 1): D3's entry places read the function's FORMALS (their entry values), not the body's copies: the entry place of a `reads_range` atom: the quantifier's `a[k]` and `cerastes_old(a[k])` over `k < n` of a range the requires only READS: verifies (a loop that writes nothing keeps the read permission). The twin reaches `a[n]`: negative/old_loop_entry_reads_range_past.c
// Pre-registered from record 0065 item 14 (A4 amendment) and re-read A4r (build/m4.5e2/s4/auditor-report-A4r.md, should-fix 1; probes build/m4.5e2/s4/audit-A4r/src/ and their .out files), before any run in this file: verifies
#include <cerastes.h>

CERASTES_PURE bool same(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void f([[maybe_unused]] const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n >= 0 && n < 1000)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same, a, n + 0))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    i = i + 1;
  }
}
