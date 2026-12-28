// expect: rejected cerastes-config_macro_read @ L16
// expect: rejected cerastes-config_macro_read @ L19
// expect: rejected cerastes-config_macro_read @ L22
// expect: rejected cerastes-config_macro_read @ L25
// mode: c++20; platform: linux
// twin: tests/annotations/config_read_cpp_feature_test_unlisted.cpp
// Pins: record 0011, amendment of 2026-12-28, (3) (question 2137): four feature-test macros are on the closed list: `__cpp_modules`, which only the front end predefines, `__cpp_lib_modules`, which libstdc++ defines from it, and the two that g++ alone has.
// Pre-registered from record 0011's amendment (3), before any run of this file.
#include <version>
#include <type_traits>
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
#ifdef __cpp_modules  // <- here
  ;
#endif
#ifdef __cpp_lib_modules  // <- here
  ;
#endif
#ifdef __cpp_lib_is_layout_compatible  // <- here
  ;
#endif
#ifdef __cpp_lib_is_pointer_interconvertible  // <- here
  ;
#endif
  return 0;
}
