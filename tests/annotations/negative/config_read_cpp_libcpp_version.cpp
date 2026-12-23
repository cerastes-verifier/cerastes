// expect: rejected cerastes-config_macro_read @ L8
// mode: c++20
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: C++, group C: `_LIBCPP_VERSION` (cerastes reads libc++, a native g++ reads libstdc++, where it is undefined)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#include <cstddef>
#if _LIBCPP_VERSION > 0
#define LIBCPP 1
#else
#define LIBCPP 0
#endif

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return LIBCPP;
}
