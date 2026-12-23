// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 10 (group D): `#ifdef __GNUC__`, the commonest portability test: cerastes emulates Clang 21 (`__GNUC__` 4) while the build may be gcc 16, an older Clang or Apple clang (route: direct read)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#ifdef` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#ifdef __GNUC__
#define GNU 1
#else
#define GNU 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return GNU;
}
