// expect: rejected cerastes-annotation_changes_program @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_stringize.c
// Pins: `#` on the expanded annotation as an array bound (probe d3): the string holds `[[cerastes::check(1)]]` for cerastes and nothing for another compiler. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 1 (`sizeof("")`); the claim r > 1 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)

int h(void)
    CERASTES_ENSURES(r, r > 1)
{
  char a[sizeof(XSTR(CERASTES_CHECK(1)))];  // <- here
  return (int)sizeof(a);
}
