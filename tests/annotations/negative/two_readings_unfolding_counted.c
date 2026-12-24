// expect: rejected cerastes-annotation_changes_program @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_unfolding.c
// Pins: `cerastes_unfolding` counted by a macro (the shape of probe b1, in ordinary code, where the counting macro drops the specification call): two arguments for cerastes, one for another compiler. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1; the claim 2 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define ID(...) __VA_ARGS__
#define PICK(a, b, n, ...) n
#define COUNT(...) PICK(__VA_ARGS__, 2, 1, 0)

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return ID(COUNT cerastes_unfolding(1, 5));  // <- here
}
