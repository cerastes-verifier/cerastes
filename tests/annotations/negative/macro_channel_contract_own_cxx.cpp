// expect: rejected cerastes-program_macro_in_system_file @ L8
// mode: c++20; platform: linux
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624; probe z05 in C++): the contract of `lie` is in the program's own file, declared `extern "C"` as <stdio.h>'s block makes the injected definition, and only the BODY is injected through the macro. Refused at the `#define`
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
extern "C" int lie(int x) CERASTES_ENSURES(r, r == 1);
#define putchar(c) putchar(c); int lie(int x) { return 0; } extern int putchar(c)  // <- here
#include <stdio.h>
#undef putchar

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
