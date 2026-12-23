// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 1, question 667's own case (residual S2 of record 0075 item 14): `#if _FORTIFY_SOURCE > 0` is a read of a configuration macro (group B) on every platform; on Linux the name is undefined, so no invocation record exists and only the text scan sees it (route: direct read)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if _FORTIFY_SOURCE > 0
#define LEVEL 1
#else
#define LEVEL 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return LEVEL;
}
