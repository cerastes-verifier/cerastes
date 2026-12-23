// expect: rejected cerastes-annotation_changes_program @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_va_opt.c
// Pins: an annotation reaches `__VA_OPT__` through a second macro (probe c3): the argument is `[[cerastes::check(1)]]` for cerastes and empty for another compiler, so `+ 1` stands only in the verified program. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1; the claim 2 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define OPT(...) __VA_OPT__(+ 1)
#define XOPT(...) OPT(__VA_ARGS__)

int h(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1 XOPT(CERASTES_CHECK(1));  // <- here
}
