// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624; probe z03): the macro injects only a DECLARATION with a contract (`int lie(int x) ensures r == 1;`) and no body anywhere: today the documented one-unit assumption trusts it; the new rule refuses the program at the `#define`, where the injection is, before the call of `lie`
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1); extern int putchar(c)  // <- here
#include <stdio.h>
#undef putchar

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
