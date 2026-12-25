// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d) question 1714: a system file's own `#if` and `#elif` lines are read, and the refusal is reported at the `#include` of the verified file that brings the header in. The line reaches a system macro that holds the number (`SYSFIX_BIG`)
// Pre-registered from record 0011 item 4 (c) and (d) as amended by question 1714, before the build with the amended rule exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_own_condition_reached.h>  // <- here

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
