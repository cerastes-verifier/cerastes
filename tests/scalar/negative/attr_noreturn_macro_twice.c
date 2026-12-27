// expect: rejected cerastes-unsupported_attribute @ L11
// mode: c23, c++20
// twin: tests/scalar/attr_allowed_ok.c
// Pins: 0011, the amendment, (b) "one event": one macro invokes `NR` twice, once where the attribute is kept (on `stop`, an entry the encoder accepts) and once where it is dropped (before the static assertion). Both events have one whole position, so the kept entry must not answer for the dropped one
// Pre-registered from record 0011 (the amendment of 2026-12-26) before the code: one report at the position (the correction, if the reader prints two, is question 160's)
#include <cerastes.h>

#define NR __attribute__((noreturn))
#define BOTH NR void stop(void); NR static_assert(1, "");

BOTH

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
