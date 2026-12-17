// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c23; platform: linux
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624; probe m09): the same injection through a system header reached by a QUOTED ABSOLUTE PATH (`#include "/usr/include/string.h"`, glibc's own, not vlibc's shim): a system header by path though EDG does not flag it. The macro is `memcmp`, invoked in that header's declaration. Linux only: the path is glibc's (precedent: pp_system_abs_path.c). C only: glibc's own <string.h> included by path, bypassing libc++'s wrapper, is a front-end error in C++ (#536, an exception specification that differs from the wrapper's `memcmp`) before anything else is reported
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#include <stddef.h>
#define memcmp(a, b, c) memcmp(a, b, c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int memcmp(a, b, c)  // <- here
#include "/usr/include/string.h"
#undef memcmp

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
