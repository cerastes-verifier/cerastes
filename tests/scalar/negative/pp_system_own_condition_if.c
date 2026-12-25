// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d) question 1714: a system file's own `#if` and `#elif` lines are read, and the refusal is reported at the `#include` of the verified file that brings the header in. Here the constant 2^63 stands on an `#if` line of the header: the front end took `-1 <` it as true and GCC and Clang take it as false, so that the program read the other definition of `SYSFIX_SYS` than the built one (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 (c) and (d) as amended by question 1714, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_own_condition_if.h>  // <- here

#if SYSFIX_SYS
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
