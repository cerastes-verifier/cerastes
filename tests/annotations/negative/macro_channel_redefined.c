// expect: rejected cerastes-program_macro_in_system_file @ L9
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_undef_before_include.c
// Pins: 0011 item 4 (question 624; Audit M item 5 (c)): `#define`, `#undef`, `#define` again before `<stdio.h>`: the macro that is live where the header expands `putchar` is the SECOND definition, and the refusal is at its line (L9), not at the first (L7), which the `#undef` ended. The twin is macro_channel_undef_before_include.c (the same injecting macro, `#undef`'d and not defined again)
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624) and Audit M item 5 ((c)), before any run on frozen/m2: refused at the line marked, once, with `program_macro_in_system_file`
#include <cerastes.h>
#define putchar(c) putchar(c)
#undef putchar
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)  // <- here
#include <stdio.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
