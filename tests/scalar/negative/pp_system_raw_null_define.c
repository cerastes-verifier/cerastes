// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: how a system file is read (record 0011 item 4, Audit F3): a system file that holds a null character anywhere is refused outright, at the `#include`. The shape is Audit F2's B1: the definition of a pasting macro of a name outside ASCII stands behind the null character, where neither the reader of verified files nor rule (i) saw it; the front end took `-1 <` the pasted number as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 ((i) and (c) and (d), how a system file is read), before the build with the raw reading of system files exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_raw_null_define.h>  // <- here

#if -1 < SYSFIX_RAW_NULL_DEFINE
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
