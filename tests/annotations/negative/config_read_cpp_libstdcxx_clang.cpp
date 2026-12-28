// expect: rejected cerastes-config_macro_read @ L9
// mode: c++20; platform: linux
// twin: tests/annotations/config_own_macro_cpp.cpp
// verify-options: --stdlib=libstdc++
// Pins: record 0011 item 4, "No configuration macro read in a verified file", route (a) in C++: libstdc++'s `_GLIBCXX_CLANG` is `__clang__`: tainted, refused where the program writes it. A g++ build takes the other arm. The counterpart of config_read_cpp_libcpp_clang_ver.cpp.
// Pre-registered from record 0083 item 9 and record 0011 item 4, for the counterpart programs that the il-analyst measured on the base driver (S/il-analyst/counterparts.md), before any run of this file.
#include <cerastes.h>
#include <cstdlib>
#if _GLIBCXX_CLANG > 0  // <- here
#define CLANG 1
#else
#define CLANG 0
#endif

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return CLANG;
}
