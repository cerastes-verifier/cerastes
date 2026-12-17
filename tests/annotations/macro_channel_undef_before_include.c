// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4, "No program macro inside a trusted file" (question 624), the other repair: the macro of the probe z01 is defined, then `#undef`'d BEFORE `<stdio.h>`, so the header expands nothing of the program's. The program verifies. The twin is negative/macro_channel_stdio_body.c (the `#undef` moved after the include: the macro is live where `putchar` is declared)
// Pre-registered from record 0011 item 4's sub-item and part-m-encoder.md section 5 item 16 (question 624), before any run on the fix: verifies in both modes (no invocation of the macro exists: no record; reasoned from the design, no run on the fix yet)
#include <cerastes.h>
#define putchar(c) putchar(c); int lie(int x) CERASTES_ENSURES(r, r == 1) { return 0; } extern int putchar(c)
#undef putchar
#include <stdio.h>

int lie(int x)
    CERASTES_ENSURES(r, r == 0)
{
  return x - x;
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return lie(0);
}
