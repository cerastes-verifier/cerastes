// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (i) question 1715: a system header's macro of a name outside ASCII refuses the program at the `#include`, used or not: nothing here names it
// Pre-registered from record 0011 item 4 (i) as amended by question 1715, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_nonascii_unused.h>  // <- here

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
