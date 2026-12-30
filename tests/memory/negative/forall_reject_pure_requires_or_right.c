// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/forall_call_argument.c
// Pins: record 0086 item 8: in the `requires` of a `pure` function a quantifier on the right of `||` is no top-level conjunct
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

CERASTES_PURE int first(const int *a, int n, int m)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n) && (m == 0 || cerastes_forall(nonneg, a, n)))
{
  return a[0] + 0 * m;
}
