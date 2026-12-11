// expect: error conversion @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_pure_value.c
// Pins: 0074 items 4 and 15: `cerastes_seq_of(signed char, 128)` in a ghost initializer: the element's `conversion` row fails at the statement's line (a ghost local has no result and no implied `ensures`, so one error)
// Pre-registered from record 0074 (Part G), before any run: one error, `conversion` at the initializer's line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

void narrow(void)
{
  CERASTES_GHOST(cerastes_seq(signed char) s = cerastes_seq_of(signed char, 128));  // <- here
}
