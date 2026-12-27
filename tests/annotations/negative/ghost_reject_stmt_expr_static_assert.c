// expect: rejected expr_not_constant @ L9
// mode: c23, c++20
// twin: tests/annotations/ghost_int_earlier_value.c
// Pins: Audit M1 item 2: a `static_assert` would read what a ghost write leaves; a native build asserts `1 == 2`
#include <cerastes.h>

int f(void)
{
  static_assert(({ int r = 1; CERASTES_GHOST(r = 2); r; }) == 2, "ghost");  // <- here
  return 0;
}
