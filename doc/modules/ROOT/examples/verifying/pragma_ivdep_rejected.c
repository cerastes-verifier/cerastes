// expect: rejected cerastes-unsupported_pragma @ L15
// mode: c23, c++20
// `GCC ivdep` promises that the iterations do not depend on each other; here each one reads what the one before it wrote.
// Derived from tests/scalar/negative/pragma_ivdep.c.
// tag::source[]
#include <cerastes.h>

int ramp(void)
    CERASTES_ENSURES(r, r == 7)
{
  int a[8] = {0};
  int i = 1;
  CERASTES_INVARIANT(1 <= i && i <= 8 && a[i - 1] == i - 1)
  CERASTES_DECREASES(8 - i)
#pragma GCC ivdep
  while (i < 8) {
    a[i] = a[i - 1] + 1;
    i++;
  }
  return a[i - 1];
}
// end::source[]
