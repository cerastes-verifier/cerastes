// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (c) and (d), how a system file is read (Audit F2 B1): a system header's `__has_include` with a comment before its `(` holds a slash and a star in its header name, which the reader of verified files took for a comment to the end of the file, so that the plain condition after that group, with the constant 2^63, was not read. The front end took it as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 ((c) and (d), how a system file is read), before the build with the raw reading of system files exists: one error at the marked line.
#include <cerastes.h>
#include <sysfix_raw_has_include_star.h>  // <- here

#if SYSFIX_RAW_STAR
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
