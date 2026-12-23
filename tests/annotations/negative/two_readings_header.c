// expect: rejected cerastes-annotation_changes_program @ tests/annotations/headers/two_readings_opt.h:L10
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_header.c
// Pins: the annotation changes the program in a header of the program: the error names the header's line. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1; the claim 2 of the header's function verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the header's marked line.
#include "../headers/two_readings_opt.h"

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return two_readings_one();
}
