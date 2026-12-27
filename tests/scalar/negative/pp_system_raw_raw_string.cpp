// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d), how a system file is read (Audit F3 F3-2): a system header's condition goes on to the next line inside a raw string literal, where the constant 2^63 stands. The raw reading ended the condition at the line's end. The front end took the condition as true and G++ and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 ((c) and (d), how a system file is read), before the build with the amended reading exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_raw_raw_string.h>  // <- here

#if SYSFIX_RAW_STRING
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
