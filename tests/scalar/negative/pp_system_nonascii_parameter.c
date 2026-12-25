// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (i) question 1715: a system macro's PARAMETER of a name outside ASCII refuses the program at the `#include`, the macro's own name being ASCII. Refused beyond the need on this shape: GCC and Clang take the condition below as true too (cerastes verified the claim)
// Pre-registered from record 0011 item 4 (i) as amended by question 1715, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_nonascii_parameter.h>  // <- here

#if SYSFIX_NA_PARAMETER
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
