// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d), how a system file is read (Audit F3 F3-1): a system header's condition holds a slash and a star in a header name, whose closing star and slash overlap the start of a real comment that runs on to the next line, where the constant 2^63 stands. The raw reading ended the condition before that line. The front end took the condition as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 ((c) and (d), how a system file is read), before the build with the amended reading exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_raw_comment_in_false.h>  // <- here

#if SYSFIX_RAW_COMMENT
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
