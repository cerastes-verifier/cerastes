// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E3, the strict reading (question 672 (iii)): a listed name in a group the preprocessor skips is a read
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the line inside the `#if 0` group. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if 0
int skipped = __EDG__;
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
