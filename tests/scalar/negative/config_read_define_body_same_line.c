// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_define_operand.c
// Pins: E3: the operand of the `#define` is exempt, the same line's replacement list reads the name: one error at that line (writing a macro is not reading it, reading it in its own body is)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#define` line (the body's read; the operand is exempt). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define __OPTIMIZE__ __OPTIMIZE__

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
