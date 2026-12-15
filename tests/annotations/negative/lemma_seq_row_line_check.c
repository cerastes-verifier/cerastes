// expect: error out-of-bounds @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_check_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the row of `cerastes_seq_at(s, 2)` in a `CERASTES_CHECK` in a lemma's body is reported at the check's own line, not at the lemma's first line (only `cerastes_seq_len(s) >= 1` is known; one error)
// Pre-registered from the owner's answer to question 1 (session 6), before any run: one error, category `out-of-bounds` at the marked line (the check). Twin: lemma_seq_row_line_check_ok.c (the same lemma with `3 <= cerastes_seq_len(s)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void third_is_small(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
{
  CERASTES_CHECK(cerastes_seq_at(s, 2) <= INT_MAX);  // <- here
})
