// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_after_include.c
// Pins: 0011 item 4 (question 624; probe z04): the macro injects the declaration with the contract and the program defines `lie` honestly (`return 0` against `r == 1`). Without the new rule that is a verification error at `lie`'s return; with it the program is refused first, at the `#define`: the rule is a refusal of the macro, not of what it did (strict reading: undefined in C23 7.1.3). The refusal is the last gate before the Viper is written, so no other diagnostic is reported before it
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1); extern int putchar(c)  // <- here
#include <stdio.h>
#undef putchar

int lie(int x)
{
  return x - x;
}

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
