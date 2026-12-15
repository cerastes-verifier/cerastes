// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the twin of negative/lemma_seq_row_line_local.c: with `3 <= cerastes_seq_len(s)` the local's `cerastes_seq_drop(s, 3)` row holds
// Pre-registered from the owner's answer to question 1 (session 6), before any run: verifies in both modes. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void drop_three(cerastes_seq(int) s)
    CERASTES_REQUIRES(3 <= cerastes_seq_len(s))
{
  cerastes_seq(int) t = cerastes_seq_drop(s, 3);
  CERASTES_CHECK(0 <= cerastes_seq_len(t));
})
