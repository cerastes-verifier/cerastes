// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: c2 list, route (a): <float.h>'s `FLT_EVAL_METHOD` expands `__FLT_EVAL_METHOD__` (a listed name: it differs with `-mfpmath` and `-ffast-math`), so the program's read of `FLT_EVAL_METHOD` is refused where it is written (the tainted set was measured on Linux: `platform: linux`)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the reached name, at the `#if` line (the expansion record reaches the same line: one error). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#include <float.h>
#if FLT_EVAL_METHOD == 0
#define EVAL 0
#else
#define EVAL 1
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return EVAL;
}
