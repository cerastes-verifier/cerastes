// expect: rejected cerastes-annotation_changes_program @ L12
// mode: c23, c++20
// twin: tests/annotations/two_readings_hand_written.c
// Pins: a `#` line inside an annotation group: taking the group away would take the line along, so the program is refused at that line (audit probe e40.c). The group is written by hand, so the file is not for another compiler's `-Werror`; the claim is right for every build (fail-closed pin).
// Pre-registered from record 0011 item 4, sub-item "No annotation that changes the program beside it" (question 1020), before the build with the check exists: one error, `annotation_changes_program`, at the marked line.
#include <cerastes.h>

int f(int a)
    CERASTES_ENSURES(r, r == a)
{
  [[cerastes::check(a >= 0 ||
#pragma pack()  // <- here
                    a < 0)]];
  return a;
}
