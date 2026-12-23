// expect: rejected cerastes-config_macro_read @ L7
// mode: c++20
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: C++, group B: `__GXX_RTTI` is set by `-fno-rtti`, which cerastes does not model
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if defined(__GXX_RTTI)
#define RTTI 1
#else
#define RTTI 0
#endif

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return RTTI;
}
