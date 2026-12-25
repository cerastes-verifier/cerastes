// expect: rejected cerastes-ambiguous_source_text @ L11
// expect: rejected cerastes-ambiguous_source_text @ L16
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) a signed suffix on a number from 2^63 is not the accepted shape (rule (d) would report the constant that the paste forms), at 2^63 itself and at 2^64 - 1. The boundary below, 2^63 - 1, and the unsigned suffix from 2^63 are in the positive
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#if SYSFIX_SIGNED_ALL != 0  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif
#if SYSFIX_SIGNED_2_63 != 0  // <- here
#define SEEN_B 1
#else
#define SEEN_B 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  return SEEN_A + SEEN_B;
}
