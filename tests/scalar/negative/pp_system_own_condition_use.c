// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d) question 1714: a number written on a system file's own `#if` line gets no allowance, as on a program's own line. Here 2^64-1 stands on the header's line as the number of a use of a known constant macro (`SYSFIX_OC_UL_C`, `c ## UL`), which a system LIST may hold (question 1708: `SYSFIX_UL_PAREN` of the twin's header)
// Pre-registered from record 0011 item 4 (c) and (d) as amended by question 1714, after the build of that rule and before this file was first run: one error at the marked line. Refused beyond the need: GCC and Clang take the line as true too.
#include <cerastes.h>
#include <sysfix_own_condition_use.h>  // <- here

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
