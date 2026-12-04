// expect: rejected cerastes-unsupported_annotation @ L15
// mode: c23, c++20
// twin: tests/memory/forall_requires_read.c
// Pins: 0061 item 1 (M4.5e2): a quantified read through &a[1] is not a bare pointer parameter: unsupported_annotation
// Pre-registered from record 0061 item 1 (Part B), before the code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

void use(const int *a, int n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n) && n > 1 && cerastes_forall(nonneg, &a[1], n - 1))
    CERASTES_ENSURES(cerastes_reads_range(a, n))
{
  CERASTES_CHECK(0 == 1); /*W*/
  (void)a;
  (void)n;
}
