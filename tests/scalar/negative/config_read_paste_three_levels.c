// expect: rejected cerastes-config_macro_read @ L10
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E3: the pieces of `__OPTIMIZE__` pass through three levels of pasting macros before they meet (the formed-name pool reaches a fixpoint over the macros)
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the formed name, at the `#if` line (the earliest place that supplies a piece). The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define C1(a, b) a##b
#define C2(a, b) C1(a, b)
#define C3(a, b) C2(a, b)
#if C3(__OPTIM, IZE__)
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
