// expect: rejected cerastes-annotation_macro_changed @ L6
// mode: c23, c++20
// twin: tests/annotations/two_readings_unfolding.c
// Pins: record 0008 item 2 and question 1020: the header's guard and the lemma's anchor are spelled `_Static_assert`, and the comparison of the two readings knows them by that name, so a program may not define it. `_Static_assert` is a fixed name: any definition of the program is refused.
// Pre-registered before the build with the name in the fixed list exists: one error, `annotation_macro_changed`, at the `#define`.
#define _Static_assert(...) extern int ignored_
#include <cerastes.h>

int h(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
