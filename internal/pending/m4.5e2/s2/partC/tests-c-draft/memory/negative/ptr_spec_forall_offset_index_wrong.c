// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/memory/ptr_spec_forall_offset_args.c
// Pins: 0065 item 10: the quantifier covers elements 1..n-1 only (`p + 1`): the body reads `p[0]`, which it does not cover, so `r >= 0` is not proved: with the base's offset dropped from the index the quantifier would cover element 0 and a false postcondition would verify
// Pre-registered from record 0065 items 8 to 10 (Part C, session 2 draft), before any run: one postcondition at the return
#include <cerastes.h>

CERASTES_PURE bool nonneg(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] >= 0;
}

int zeroth(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && 1 < n && cerastes_forall(nonneg, p + 1, n - 1))
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r >= 0)
{
  (void)n;
  return p[0];  // <- here
}
