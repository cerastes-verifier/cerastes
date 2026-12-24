// expect: rejected cerastes-annotation_changes_program @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_unit_test_macro.c
// Pins: an annotation decides a `#if` (probe f2): the condition is true for cerastes and false for another compiler, and no annotation stands in either program. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 2; the claim 1 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define OPT(...) __VA_OPT__(+ 1)

#if 0 OPT(CERASTES_CHECK(1))
int h(void) CERASTES_ENSURES(r, r == 1) { return 1; }  // <- here
#else
int h(void) CERASTES_ENSURES(r, r == 1) { return 2; }
#endif
