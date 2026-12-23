// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 item 4 (a): `__VA_OPT__(,)`, the replacement of the refused GNU comma form, is read alike by the front end, gcc and clang: the program verifies. The twin is negative/pp_va_opt_comma_precondition.c
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) (a) and M4.6 session 11's il-analyst report 3's successor (report 4 section 5), before the build with the rule exists: verifies.
#include <cerastes.h>

static int add2(int a, int b)
    CERASTES_REQUIRES(a >= 0 && a <= 100 && b >= 0 && b <= 100)
    CERASTES_ENSURES(r, r == a + b)
{
  return a + b;
}

#define ADD(a, ...) add2(a __VA_OPT__(,) __VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 3)
{
  return ADD(1, 2);
}
