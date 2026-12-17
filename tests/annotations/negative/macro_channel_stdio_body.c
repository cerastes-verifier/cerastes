// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_undef_before_include.c
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624; probe z01, the unsound shape on `main`): a macro named like `putchar` that expands, where `<stdio.h>` declares `putchar`, to the declaration, a function `lie` with a trusted contract (`r == 1`) and a body that returns 0, and `extern int putchar(c)`: `lie`'s position is the system header's, so `main` never verified its body and trusted its contract, and `f` verified. Refused at the program's `#define`, once. Linux: the declaration is glibc's. The twin is macro_channel_undef_before_include.c, the same macro `#undef`'d before the include
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" and build/m4.6/s3/part-m-encoder.md section 5 (question 624), before any run on the fix: the fix build (frozen/m) does not exist yet; the test-mutator confirms the tag and the line on it and a hand correction is possible (question 160)
#include <cerastes.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)  // <- here
#include <stdio.h>
#undef putchar

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
