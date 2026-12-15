// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the twin of negative/lemma_seq_row_line_check.c: with `3 <= cerastes_seq_len(s)` the check's `cerastes_seq_at(s, 2)` row holds
// Pre-registered from the owner's answer to question 1 (session 6), before any run: verifies in both modes. UNSURE: that `cerastes_seq_at(s, 2) <= INT_MAX` holds for an `int` element. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void third_is_small(cerastes_seq(int) s)
    CERASTES_REQUIRES(3 <= cerastes_seq_len(s))
{
  CERASTES_CHECK(cerastes_seq_at(s, 2) <= INT_MAX);
})
