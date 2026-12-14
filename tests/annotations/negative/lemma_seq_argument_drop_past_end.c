// expect: error out-of-bounds @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_argument_drop.c
// Pins: 0074 item 16 (d) and item 18 (a call's rows at the ghost statement): the sequence argument `drop(s, 1)` is itself evaluated with `drop`'s own row (`1 <= len(s)`), at the ghost statement: for an empty `s` the argument is undefined (one error there; the lemma's `requires` is `true`, so only the argument's row fails)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error at the marked line; category `out-of-bounds`, as `ghost_init_drop_negative.c`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void anything(cerastes_seq(int) t)
    CERASTES_REQUIRES(1 == 1)
{
})

void use_drop([[maybe_unused]] int k)
    CERASTES_REQUIRES(k == 0)
{
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_empty(int));
  CERASTES_GHOST(anything(cerastes_seq_drop(s, 1)));  // <- here
}
