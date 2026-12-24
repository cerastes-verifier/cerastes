// expect: rejected cerastes-annotation_changes_program @ L11
// mode: c23, c++20
// twin: tests/annotations/two_readings_hand_written.c
// Pins: the reading of another compiler fails (an `#error` that only it reaches), so it cannot be compared: refused, never skipped. Native binary: none, clang-21, gcc, clang++-21 and g++ all stop at the `#error`; cerastes verified the file before the check
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

#define OPT(...) __VA_OPT__(+ 1)

#if !(0 OPT(CERASTES_CHECK(1)))
#error "no build for another compiler"  // <- here
#endif

int h(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
