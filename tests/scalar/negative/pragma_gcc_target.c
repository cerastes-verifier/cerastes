// expect: rejected cerastes-unsupported_attribute @ L9
// mode: c23, c++20
// twin: tests/scalar/pragma_diagnostic_ok.c
// Pins: 0017, the amendment, item 2 (an older refusal keeps its report): `#pragma GCC target` becomes an attribute of the function that follows, which the encoder refuses at the function's line; the closed list, a last gate, adds no second report
// Pre-registered from record 0017 (the amendment of 2026-12-26) and Part G's report before the test's first run
#include <cerastes.h>

#pragma GCC target("sse4.2")
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
