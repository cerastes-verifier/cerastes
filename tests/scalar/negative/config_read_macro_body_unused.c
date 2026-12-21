// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_define_operand.c
// Pins: design 3.2 test 5, the strict reading (question 672 (iii)): a macro whose replacement list holds a listed name is refused where it is written, used or not (route: direct read)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#define` line (the macro is never used, so no second error). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define M __EDG__

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
