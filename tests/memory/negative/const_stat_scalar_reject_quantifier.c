// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_reads_param.c
// Pins: M8: `&K` as an argument of `cerastes_forall`: refused because a quantifier's pointer argument cannot be the address of a cell, not by the read-only rule
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

static const int K = 5;

CERASTES_PURE bool positive(int i, const int *a, int n)
{
  return !(0 <= i && i < n) || a[i] > 0;
}

int main(void)
{
  CERASTES_CHECK(cerastes_forall(positive, &K, 1));  // <- here
  return 0;
}
