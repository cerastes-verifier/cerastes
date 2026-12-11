// expect: error conversion @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_pure_value.c
// Pins: 0074 items 4 and 15: `cerastes_seq_of(signed char, -129)` in a ghost initializer: the LOWER bound of the element's `conversion` row fails at the statement's line (ghost_init_element_range.c pins the upper bound, 128)
// Pre-registered from the Task 3 mutation lane (weakening the lower bound of the row to -129 left ghost_init_element_range.c unchanged), before any run: one error, `conversion` at the marked line
#include <cerastes.h>
#include <stddef.h>

void narrow(void)
{
  CERASTES_GHOST(cerastes_seq(signed char) s = cerastes_seq_of(signed char, -129));  // <- here
}
