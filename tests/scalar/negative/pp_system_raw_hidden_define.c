// expect: rejected cerastes-ambiguous_source_text @ L8
// mode: c23, c++20
// verify-options: --cerastes_verify_selftest=system_fixture
// twin: tests/scalar/pp_system_own_condition_ok.c
// Pins: (i), how a system file is read (record 0011 item 4): the raw reading finds a `define` that the reader of verified files misses. A system header's `__has_include` with a comment before its `(` holds a slash and a star in its header name, which that reader takes for a comment to the end of the file, so that the pasting macro of a name outside ASCII defined after the group was not seen, and the paste rule misses the name: the front end took `-1 <` the pasted number as true and GCC and Clang take it as false (cerastes verified the claim below)
// Pre-registered from record 0011 item 4 (i) and its sentence that the raw reading finds a `define`; written after the build with that reading, proven on the binary before it (3dfdf21c verified the claim): one error at the marked line.
#include <cerastes.h>
#include <sysfix_raw_hidden_define.h>  // <- here

#if -1 < SYSFIX_RAW_HIDDEN_DEFINE
#define SEEN 1
#else
#define SEEN 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return SEEN;
}
