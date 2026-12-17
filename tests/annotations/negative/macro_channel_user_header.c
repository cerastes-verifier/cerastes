// expect: rejected cerastes-program_macro_in_system_file @ tests/annotations/headers/macro_channel_inject.h:L5
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_undef_before_include.c
// Pins: 0011 item 4 (question 624): the program macro of the probe z01 is defined in a USER HEADER (a verified file, tests/annotations/headers/macro_channel_inject.h), not in the main file, and is live when `<stdio.h>` is included: refused, reported at the `#define` in the header (the program's file, not the system header's). The twin is macro_channel_undef_before_include.c (the same macro `#undef`'d before the include)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#include "../headers/macro_channel_inject.h"
#include <stdio.h>
#undef putchar

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
