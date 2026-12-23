// expect: rejected cerastes-config_macro_read @ none
// mode: c23, c++20; platform: linux
// verify-options: -DX=FLT_EVAL_METHOD
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: a macro of the command line whose replacement list names a TAINTED macro (`FLT_EVAL_METHOD`, which <float.h> defines from `__FLT_EVAL_METHOD__`) is refused with no position even when unused: one error, `@ none` (the tainted set was measured on Linux: `platform: linux`)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error with no position and nothing else. The test-mutator confirms or corrects the lines on the next frozen build (question 160).
#include <cerastes.h>
#include <float.h>

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
