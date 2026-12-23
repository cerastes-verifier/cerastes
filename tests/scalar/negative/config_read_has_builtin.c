// expect: rejected cerastes-config_macro_read @ L7
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: design 3.2 test 10 (group E): `__has_builtin` is a macro of the front end that answers for the front end, not for the build compiler (routes: direct read and the expansion record at one line: one error)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if __has_builtin(__builtin_expect)
#define HAS 1
#else
#define HAS 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return HAS;
}
