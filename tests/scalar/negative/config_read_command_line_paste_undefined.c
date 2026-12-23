// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// verify-options: '-DX=__OPTIM ## IZE__'
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: Audit A item 2: an UNDEFINED listed name (`__OPTIMIZE__`) formed by `##` inside the body of a command-line macro, read by the program's `#if X`: the body names no listed name and `X` is not tainted, so only the formed-name route sees it: refused with no position
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (c5 is not frozen yet): one error, `@ none`; UNSURE whether the program's own `#if X` line is reported too (no record exists for the undefined name): the first run decides. The test-mutator confirms or corrects it on the next frozen build (question 160). CORRECTED after its first run on c6 (question 160): `@ none` became `@ L8`: c6 reports one error, at the program's `#if X` line (L8), and none without a position, because the command-line body `__OPTIM ## IZE__` holds no listed name as text (so the positionless refusal does not apply) and the formed-name route reports at the line of the use; the UNSURE above is settled that way.
#include <cerastes.h>
#if X
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
