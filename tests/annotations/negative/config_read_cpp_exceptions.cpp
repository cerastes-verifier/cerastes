// expect: rejected cerastes-config_macro_read @ L7
// mode: c++20
// twin: tests/annotations/config_own_macro_cpp.cpp
// Pins: C++, group B: `__cpp_exceptions` is set by `-fno-exceptions`, which cerastes does not model (undefined under cerastes: no invocation record)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the direct read, at the `#ifdef` line. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#ifdef __cpp_exceptions
#define EXC 1
#else
#define EXC 0
#endif

int f()
    CERASTES_ENSURES(r, r == 0)
{
  return EXC;
}
