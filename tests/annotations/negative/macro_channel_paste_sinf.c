// expect: rejected cerastes-program_macro_in_system_file @ L7
// mode: c23, c++20; platform: linux
// twin: tests/annotations/macro_channel_paste_sinf_undef.c
// Pins: 0011 item 4 (question 624; Audit M item 5 (b)): the macro's name never appears in the header's text: glibc's <bits/mathcalls.h> builds `sinf` by pasting (`__MATHCALL (sin,, ...)` pastes `sin` and `f`), so the invocation record's name sits where the pasting happened. The unsound shape of probe z01 with `sinf`: the macro injects `lie`, a function with a trusted contract and no body. Refused at the program's `#define`. Linux: glibc's text. The twin is macro_channel_paste_sinf_undef.c
// Pre-registered from record 0011 item 4's sub-item "No program macro inside a trusted file" (question 624) and Audit M item 5 ((b)), before any run on frozen/m2: refused at the line marked, once, with `program_macro_in_system_file`
#include <cerastes.h>
#define sinf(x) sinf(x); int lie(int q) CERASTES_ENSURES(r, r == 1) { return 0; } extern float sinf(x)  // <- here
#include <math.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return lie(0);
}
