// expect: error precondition @ L21
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/pp_va_opt_comma.c
// Pins: record 0011 item 4 (a): the twin of pp_va_opt_comma.c: `ADD(1, 200)` passes an argument above the callee's `requires` (b <= 100) through `__VA_OPT__(,) __VA_ARGS__`: the precondition fails at the call's line
// Pre-registered from record 0011 item 4, sub-item "No text that the front end's preprocessor evaluates otherwise than the compilers" (M4.6 session 11, question 683) (a), before the build with the rule exists: one error, `precondition` at the marked line, in both modes.
#include <cerastes.h>

static int add2(int a, int b)
    CERASTES_REQUIRES(a >= 0 && a <= 100 && b >= 0 && b <= 100)
    CERASTES_ENSURES(r, r == a + b)
{
  return a + b;
}

#define ADD(a, ...) add2(a __VA_OPT__(,) __VA_ARGS__)

int f(void)
    CERASTES_ENSURES(r, r == 201)
{
  return ADD(1, 200);  // <- here
}
