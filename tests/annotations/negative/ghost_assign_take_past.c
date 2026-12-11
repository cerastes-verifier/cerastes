// expect: error out-of-bounds @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_pure_value.c
// Pins: 0074 items 5 and 15: a ghost ASSIGNMENT (not an initializer) whose row fails at the statement's line: `h = _take(t, 4)` of a sequence of length 3
// Pre-registered from record 0074 (Part G), before any run: one error, `out-of-bounds` at the assignment's line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

void use_table(void)
{
  CERASTES_GHOST(cerastes_seq(int) t = tbl());
  CERASTES_GHOST(cerastes_seq(int) h = cerastes_seq_empty(int));
  CERASTES_GHOST(h = cerastes_seq_take(t, 4));  // <- here
}
