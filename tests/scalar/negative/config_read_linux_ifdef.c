// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: group A: `linux` is defined by cerastes in the strict modes where gcc and clang do not (`-std=c23`, `-std=c++20`), so `#ifdef linux` verifies a branch the native strict build does not compile (route: direct read)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#ifdef` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#ifdef linux
#define PLATFORM 1
#else
#define PLATFORM 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return PLATFORM;
}
