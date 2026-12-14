// expect: error precondition @ L20
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_argument_drop.c
// Pins: 0074 item 16 (d) and item 18 (a call's rows at the ghost statement): the argument is evaluated and the lemma's precondition checked on it, for an argument that is no variable (one error at the ghost statement; the `check` after is true of `s`)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: one error, category `precondition` at the marked line (the caller's ghost sequence `s` has one element, so `drop(s, 1)` is empty and the lemma's `requires 1 <= len(t)` fails at the call). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void drop_shrinks(cerastes_seq(int) t)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(t))
    CERASTES_ENSURES(cerastes_seq_len(cerastes_seq_drop(t, 1)) < cerastes_seq_len(t))
{
})

void use_drop([[maybe_unused]] int k)
{
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_of(int, k));
  CERASTES_GHOST(drop_shrinks(cerastes_seq_drop(s, 1)));  // <- here
  CERASTES_CHECK(cerastes_seq_len(s) == 1);
}
