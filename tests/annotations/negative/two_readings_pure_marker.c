// expect: rejected cerastes-annotation_changes_program @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_stringize.c
// Pins: `CERASTES_PURE` is `inline` for another compiler, not nothing: `#` sees the attribute in front of it. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 7 (`sizeof("inline")`); the claim r > 10 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define STR(...) #__VA_ARGS__
#define XSTR(...) STR(__VA_ARGS__)

int h(void)
    CERASTES_ENSURES(r, r > 10)
{
  char a[sizeof(XSTR(CERASTES_PURE))];  // <- here
  return (int)sizeof(a);
}
