// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0011 item 4 (question 1020): names outside ASCII beside annotations stay accepted (a function and a variable both named with o-umlaut and sharp s, a parameter and an array; a macro that stands for one and macros that take one and an annotation), with the token boundaries of `two_readings_utf8_boundary*` kept by both readings. A macro whose own name is outside ASCII is refused elsewhere (`ambiguous_source_text`), so the macros' names are ASCII. The twins: negative/two_readings_utf8_boundary.c, .cpp and negative/two_readings_utf8_boundary_mirror.c
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build that shows every token boundary exists: verifies in both modes (the two readings are the same tokens).
#include <cerastes.h>

#define ID(x) x
#define WRAP(...) __VA_ARGS__
#define AS_CHECK(e) CERASTES_CHECK(e)
#define SIZE größe

static int größe(int été)
    CERASTES_REQUIRES(0 <= été && été < 10)
    CERASTES_ENSURES(r, r == été + 1)
{
  AS_CHECK(été < 10);
  return été + 1;
}

static int in_a_macro(void)
    CERASTES_ENSURES(r, r == 3)
{
  WRAP(int größe = 3; AS_CHECK(größe == 3);)
  return größe;
}

int f(void)
    CERASTES_ENSURES(r, r == 9)
{
  ID(char)ID(é)[2];
  int öl = ID(sizeof)ID(é);
  CERASTES_CHECK(öl == 2);
  return SIZE(3) + öl + in_a_macro();
}
