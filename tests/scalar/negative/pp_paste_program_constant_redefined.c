// expect: rejected cerastes-ambiguous_source_text @ L13
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_paste_system_constant_use_ok.c
// Pins: (f) the program redefines a name of a system header with the text the header writes: its definition is the program's, so the name is no longer of the accepted shape
// Pre-registered from record 0011 item 4 (f) as amended by questions 1703, 1706 and 1707, before the build with the amended rule exists: one error at each marked line.
#include <cerastes.h>
#include <sysfix_stdint_shapes.h>

#undef SYSFIX_SEVEN
#define SYSFIX_SEVEN SYSFIX_UMAX_C(7)

#if SYSFIX_SEVEN == 7  // <- here
#define SEEN_A 1
#else
#define SEEN_A 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN_A;
}
