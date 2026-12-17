// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0075 item 14 (audit Q S4, `__wf`'s prior): the negated clause first, and a second clause that reads `a[0]` under a guard of its own (`r || n == 0 || a[0] != 0`): well formed by its own guard (the negated clause is no hypothesis for it); the partner of forall_not_prior_needs_neg.c
// Pre-registered from the audit Q report (S4) and record 0075 item 14 (the 597 lift), before the first run; question 160 applies to the expect line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool zero_at(size_t k, const char *a, size_t n)
{
  return !(k < n) || a[k] == 0;
}

CERASTES_PURE bool g(const char *a, size_t n)
    CERASTES_REQUIRES(cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(zero_at, a, n))
    CERASTES_ENSURES(r, r || n == 0 || a[0] != 0)
{
  return n == 0 || a[0] == 0;
}
