// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (d) (each argument an annotation expression of the parameter's type, a sequence argument need be no variable): `drop_shrinks(cerastes_seq_drop(s, 1))`, an argument built by a sequence operation over a parameter, passed to a lemma whose `requires` needs it non-empty; the call's `requires` row is proved from the ghost local `s` of two elements (an ordinary function takes no sequence parameter)
// Pre-registered from record 0074 item 16 (session 4, settled before Part L's code), before any run: verifies in both modes (twins: lemma_seq_argument_drop_precondition.c). UNSURE: (a) the call's precondition row `1 <= len(drop(s, 1))` is proved from the ghost local `s` (two elements) by the prelude's `sq_drop`/`sq_len` axioms; (b) the lemma's empty body proves `len(drop(t, 1)) < len(t)` from `1 <= len(t)`; (c) the `check` after the call is true with or without the lemma's `ensures` (it is the ensures instantiated), so the twin's one error is the call's. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_concat(cerastes_seq_of(int, k), cerastes_seq_of(int, 2)));
  CERASTES_GHOST(drop_shrinks(cerastes_seq_drop(s, 1)));
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_drop(cerastes_seq_drop(s, 1), 1)) < cerastes_seq_len(cerastes_seq_drop(s, 1)));
}
