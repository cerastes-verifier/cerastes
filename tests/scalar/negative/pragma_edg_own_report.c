// expect: rejected unrecognized_gcc_pragma @ L10
// expect: rejected unrecognized_pragma @ L11
// expect: rejected unrecognized_pragma @ L12
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment, item 2: what the front end rejects itself keeps its report: `GCC optimize` is #1675, `mark` and `omp` are #161, one report each and none of the list. It is also the only test left of #1675
// Pre-registered from record 0017 and table T-P before the code
#include <cerastes.h>

#pragma GCC optimize("O3")
#pragma mark a section
#pragma omp parallel
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
