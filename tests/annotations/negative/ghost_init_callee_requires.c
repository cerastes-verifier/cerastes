// expect: error precondition @ L18
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/ghost_seq_pure_value.c
// Pins: 0074 item 15: a ghost initializer that applies a `pure` function whose `requires` does not hold (`first(empty)`, `requires len > 0`): the callee's precondition fails at the statement's line
// Pre-registered from record 0074 (Part G), before any run: one error, `precondition` at the initializer's line; the first run may correct an expect line by hand (question 160) with the reason written in this header
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int first(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) > 0)
{
  return cerastes_seq_at(s, 0);
}

void use_first(void)
{
  CERASTES_GHOST(int f = first(cerastes_seq_empty(int)));  // <- here
}
