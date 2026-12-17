// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624): the probe z01 through `<cstdio>`, libc++'s wrapper: the macro `putchar` is invoked in glibc's <stdio.h> that `<cstdio>` includes (and `<cstdio>` itself `#undef`s `putchar` only afterwards). Refused at the `#define`. The test is a .cpp, so `<cstdio>` is the header (the .c pin includes `<stdio.h>` in both modes)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)  // <- here
#include <cstdio>
#undef putchar

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
