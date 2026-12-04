// expect: verified
// expect: native-ok
// mode: c23
// c-only: C23 folds `&*(p + 1)` to `p + 1` (session 3, settled with the advisor); C++ refuses it (ptr_spec_reject_forall_addr_deref.cpp)
// Pins: 0065 item 2 (settled with the advisor, session 3): C23's front end folds `&*(p + 1)` to `p + 1`, so as the pointer argument of a quantifier it is the offset form and it verifies (element 0 is not covered: the caller's a[0] is negative and the call verifies); C++ refuses it as `&x` of anything but a local or a member (ptr_spec_reject_forall_addr_deref.cpp): a row per mode, so this file is c23 only
// Pre-registered from record 0065 item 10 and session 3, settled with the advisor, before any run: verifies in c23. UNSURE: that cerastes' front end folds `&*(p + 1)` in a quantifier argument in C23 (edg-backend report 5 probe a33, c23 column: built)
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int second(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, &*(p + 1), n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[1];
}

int caller(void)
    CERASTES_ENSURES(r, r >= 0)
{
  int a[3] = {-1, 2, 3};
  return second(a, 3);
}
