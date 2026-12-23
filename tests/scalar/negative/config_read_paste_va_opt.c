// expect: rejected cerastes-config_macro_read @ L8
// mode: c23, c++20
// twin: tests/scalar/config_own_macro_ifdef.c
// Pins: E3: `__OPTIMIZE__` formed by `##` with a `__VA_OPT__` group on the LEFT of the paste (`__VA_OPT__(a) ## b`, both pieces are arguments at the `#if` line). The first version put `__VA_OPT__` on the right (`a ## __VA_OPT__(__VA_ARGS__)`): the base already refuses that form with `preprocessor_state_change` at the `#define` line (probe on frozen/base, 2026-12-21), so the listed name was never reached. If the formed-name pool does not model `__VA_OPT__` this program verifies: an ESCAPE, to report
// Pre-registered from record 0011 item 4, sub-item "No configuration macro read in a verified file" (questions 667 and 672), before any run on the build (it is not frozen yet): the formed name, at the `#if` line. UNSURE: the record names pasting by `##`, not `__VA_OPT__`. The test-mutator confirms or corrects the line on the c1 build (question 160).
#include <cerastes.h>
#define CATV(a, b, ...) __VA_OPT__(a) ## b
#if CATV(__OPTIM, IZE__, x)
#define FAST 1
#else
#define FAST 0
#endif

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  return FAST;
}
