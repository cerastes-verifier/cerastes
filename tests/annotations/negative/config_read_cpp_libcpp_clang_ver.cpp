// expect: rejected cerastes-config_macro_read @ L8
// mode: c++20; platform: linux
// twin: tests/annotations/config_own_macro_cpp.cpp
// verify-options: --stdlib=libc++
// Pins: E1d, route (a) in C++: libc++'s `_LIBCPP_CLANG_VER` is `(__clang_major__ * 100 + __clang_minor__)`: tainted, refused where the program writes it (libc++ only: `platform: linux`, as the tainted set was measured there). Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the reached name, at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160). Tied to libc++ (record 0083 item 9): `_LIBCPP_CLANG_VER` is libc++'s macro.
#include <cerastes.h>
#include <cstdlib>
#if _LIBCPP_CLANG_VER > 0
#define CLANG 1
#else
#define CLANG 0
#endif

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return CLANG;
}
