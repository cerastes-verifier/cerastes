// expect: rejected cerastes-annotation_changes_program @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_hand_written.c
// Pins: the program asks `#ifdef CERASTES_ATTRIBUTES_`, which <cerastes.h> defines for cerastes only: the two builds take different branches. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 2; the claim 1 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#ifdef CERASTES_ATTRIBUTES_
#define V 1
#else
#define V 2
#endif

int h(void)
    CERASTES_ENSURES(r, r == 1)
{
  return V;  // <- here
}
