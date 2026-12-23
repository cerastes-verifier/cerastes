// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_define_operand.c
// Pins: E3: a listed name inside a `#pragma` line is read as text (the pragma is accepted by the front end silently: probed with cerastes-fe on the base)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#pragma` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#pragma weak __EDG__

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
