// expect: error check @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_local.c
// Pins: 0074 items 15 and 2: a `check` of an element of a sequence ghost local that does not hold (`at(s, 2) == 4`, the element is 3; the row of `_at` holds)
// Pre-registered from record 0074 (Part G), before any run: one error, `check` at the `check` line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

void build(void)
{
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_of(int, 1, 2));
  CERASTES_GHOST(s = cerastes_seq_concat(s, cerastes_seq_of(int, 3)));
  CERASTES_CHECK(cerastes_seq_at(s, 2) == 4);  // <- here
}
