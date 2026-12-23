// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0011 item 4 (question 1020), `__VA_OPT__` beside an annotation where the two readings decide it alike: `__VA_OPT__(,)` in a call, an argument that holds a check and a `;` of its own, the same macro with no argument, and a check that stands inside `__VA_OPT__`. The twins: negative/two_readings_va_opt_direct.c, negative/two_readings_va_opt_nested.c, negative/two_readings_va_opt_nested_cpp.cpp, negative/two_readings_ghost_argument.c, negative/two_readings_uninit_marker.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>

static int add2(int a, int b)
    CERASTES_REQUIRES(0 <= a && a <= 100 && 0 <= b && b <= 100)
    CERASTES_ENSURES(r, r == a + b)
{
  return a + b;
}

#define ADD(a, ...) add2(a __VA_OPT__(,) __VA_ARGS__)
#define BLOCK(...) { __VA_ARGS__ __VA_OPT__(x = x + 1;) }
#define MAYBE_CHECK(...) __VA_OPT__(CERASTES_CHECK(__VA_ARGS__);)

int f(void)
    CERASTES_ENSURES(r, r == 5)
{
  int x = 1;
  BLOCK(CERASTES_CHECK(x == 1);)
  BLOCK()
  MAYBE_CHECK(x == 2)
  MAYBE_CHECK()
  return ADD(x, 3);
}
