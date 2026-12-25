// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (i) question 1715: a system header's function-like macro of a name outside ASCII refuses the program at the `#include`. Its list pastes a digit on (`SYSFIX_NA_é(v) v ## 8`), which the paste rule did not see under that name: the front end took `-1 <` the number as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 (i) as amended by question 1715, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_nonascii_function.h>  // <- here

#if -1 < SYSFIX_NA_FUNCTION
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
