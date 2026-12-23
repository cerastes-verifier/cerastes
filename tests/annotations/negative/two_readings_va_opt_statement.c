// expect: rejected cerastes-annotation_changes_program @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_unit_test_macro.c
// Pins: `__VA_ARGS__ __VA_OPT__(; x = 2;)`: a whole statement stands only in the verified program (probe c7). Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1; the claim 2 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define BLOCK(...) __VA_ARGS__ __VA_OPT__(; x = 2;)

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  int x = 1;
  BLOCK(CERASTES_CHECK(x == 1))  // <- here
  return x;
}
