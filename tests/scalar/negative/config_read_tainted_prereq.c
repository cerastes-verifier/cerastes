// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E1b: `__GNUC_PREREQ(5, 0)` after <stdlib.h>: a tainted name read through an `#if` (the reached-name route and the expansion record meet at one line: one error)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#include <stdlib.h>
#if __GNUC_PREREQ(5, 0)
#define NEW 1
#else
#define NEW 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return NEW;
}
