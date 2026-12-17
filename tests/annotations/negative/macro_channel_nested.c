// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23; platform: linux
// twin: tests/annotations/macro_channel_feature_gnu_source.c
// Pins: 0011 item 4 (question 624; the design's nested case, section 5 item 10): the program's macro is not named by the header's text but by the REPLACEMENT LIST of a system macro: glibc's <sys/cdefs.h> defines `__THROW` as `__attribute__ ((__nothrow__ __LEAF))` (in C), and every declaration of <stdio.h> ends in `__THROW`; the program's `__nothrow__` (here an empty macro, so the attribute's name disappears) is invoked in that replacement list, and the nested record's start is at the `#define __THROW` line of cdefs.h. Refused at the program's `#define`. C only: in C++ `__THROW` is `noexcept(true)`
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define __nothrow__  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return 0;
}
