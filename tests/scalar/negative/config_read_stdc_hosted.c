// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: c2 list (group B): `__STDC_HOSTED__` is 0 under `-ffreestanding`, which cerastes does not model; a read in an `#if` (route: direct read; the expansion record reaches the same line: one error)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if __STDC_HOSTED__
#define HOSTED 1
#else
#define HOSTED 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return HOSTED;
}
