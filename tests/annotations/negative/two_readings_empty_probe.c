// expect: rejected cerastes-annotation_changes_program @ L17
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/two_readings_hand_written.c
// Pins: the is-empty idiom (probe f1): `F __VA_ARGS__ ()` invokes `F` only where the annotation is nothing, and the text never reaches the parser. Native binary (clang-21 and gcc, -std=c23; clang++-21 and g++, -std=c++20): `h()` returns 2; the claim 1 verified before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define F(...) , 2
#define SECOND(a, b, ...) b
#define X(...) SECOND(__VA_ARGS__, 1, 1)
#define PROBE(...) X(F __VA_ARGS__ ())

int h(void)
    CERASTES_ENSURES(r, r == 1)
{
  return PROBE(CERASTES_CHECK(1));  // <- here
}
