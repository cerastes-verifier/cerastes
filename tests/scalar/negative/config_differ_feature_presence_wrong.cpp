// expect: error postcondition @ L27
// mode: c++20
// twin: tests/scalar/config_differ_feature_presence.cpp
// Pins: the twin of config_differ_feature_presence: the claim takes the `defined` of `__cpp_structured_bindings` for absent, so that the arms are really chosen by presence.
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 1211)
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
  return n;  // <- fails
}
