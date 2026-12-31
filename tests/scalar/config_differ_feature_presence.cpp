// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011 (6) (question 2157 (a)): a test for the presence of one of the six `__cpp_*` macros that every build defines, with values that differ, is read: `#ifdef`, `#ifndef`, `defined` and `!defined` in `#if` and `#elif`.
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1111)
{
  int n = 0;
#ifdef __cpp_constexpr
  n = n + 1;
#endif
#ifndef __cpp_deduction_guides
#error "no deduction guides"
#else
  n = n + 10;
#endif
#if defined __cpp_static_assert && !defined(__cpp_structured_bindings)
  n = n + 200;
#elif defined(__cpp_unicode_characters)
  n = n + 100;
#endif
#if defined(__cpp_nontype_template_args)
  n = n + 1000;
#endif
  return n;
}

int main()
    CERASTES_ENSURES(r, r == 0)
{
  return f() == 1111 ? 0 : 1;
}
