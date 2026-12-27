// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (i) question 1715: a system header's object-like macro of a name outside ASCII that holds 2^63 refuses the program at the `#include`: rule (d) did not find it under that name, the front end took `-1 <` it as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 (i) as amended by question 1715, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_nonascii_object.h>  // <- here

#if -1 < SYSFIX_NA_OBJECT
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
