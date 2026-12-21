// expect: rejected cerastes-config_macro_read @ L7
// mode: c++20
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: C++: `__has_cpp_attribute` (group E) in an `#if`, the form `<cerastes.h>` itself uses in its protected lines (exempt there, refused in the program)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): one error at the `#if` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#if __has_cpp_attribute(nodiscard)
#define HAS 1
#else
#define HAS 0
#endif

int f()
    CERASTES_ENSURES(r, r == 1)
{
  return HAS;
}
