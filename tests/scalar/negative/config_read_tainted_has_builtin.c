// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E1c: glibc's `__glibc_has_builtin(name)` expands `__has_builtin(name)`, the front end's own special macro (tainted through a listed name, group E)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#include <stdlib.h>
#if __glibc_has_builtin(__builtin_expect)
#define HAS 1
#else
#define HAS 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return HAS;
}
