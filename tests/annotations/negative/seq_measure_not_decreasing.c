// expect: error termination @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_len_compare.c
// Pins: 0074 items 6 and 7: the measure `cerastes_seq_len(s)` does not decrease: the call drops nothing (`_drop(s, 0)`)
// Pre-registered from record 0074 (Part A), before any run: termination at the recursive call (the return line)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int stuck(cerastes_seq(int) s)
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? 0 : stuck(cerastes_seq_drop(s, 0));  // <- here
}

void use_stuck(void)
{
  CERASTES_CHECK(stuck(cerastes_seq_empty(int)) == 0);
}
