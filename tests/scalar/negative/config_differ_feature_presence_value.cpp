// expect: rejected cerastes-config_macro_read @ L11
// expect: rejected cerastes-config_macro_read @ L14
// expect: rejected cerastes-config_macro_read @ L17
// expect: rejected cerastes-config_macro_read @ L19
// expect: rejected cerastes-config_macro_read @ L22
// mode: c++20
// twin: tests/scalar/config_differ_feature_presence.cpp
// Pins: record 0011 (6) (question 2157 (a)): the presence rule reads no value and no other name: a value read beside `defined`, `defined` in a macro's replacement list, the presence of a `__cpp_*` name that not every build defines, and a `defined` that a macro writes are refused.
#include <cerastes.h>

#if defined(__cpp_constexpr) && __cpp_constexpr >= 201907L
#endif

#define HAS_CONSTEXPR defined(__cpp_constexpr)
#if HAS_CONSTEXPR
#endif
#ifdef __cpp_template_auto
#endif
#ifdef __cpp_coroutines
#endif
#define DEFINED defined
#if DEFINED(__cpp_constexpr)
#endif

int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
