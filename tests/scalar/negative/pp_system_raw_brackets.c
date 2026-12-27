// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d), question 1708 on a system file's own line (Audit F2 B2): the number 2^63 is written as the argument of a constant macro in a list that a system condition reaches, and the line reaches pastes that the paste rule would refuse: they open and close a call around the use, so that the number arrives without its suffix. It was left uncounted; the front end took the condition as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 ((c) and (d), a number in a list that a system line reaches (question 1708)), before the build with the raw reading of system files exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_raw_brackets.h>  // <- here

#if SYSFIX_RAW_BRACKETS
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
