// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0011, amendment of 2026-12-28, (3): a feature-test macro that the two builds define alike is not on the list and is read. The twin is negative/config_read_cpp_feature_test_names.cpp.
// Pre-registered from record 0011's amendment (3), before any run of this file.
#include <version>
#include <cerastes.h>

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  int n = 0;
#ifdef __cpp_lambdas
  n = n + 1;
#endif
#ifdef __cpp_lib_clamp
  n = n + 1;
#endif
  return n;
}
