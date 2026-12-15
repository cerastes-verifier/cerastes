// expect: error out-of-bounds @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_take_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; the row rule of edg-backend report 4 section (4)): `cerastes_seq_take(s, 5)` in a lemma's body check, the count past the length (only `1 <= len(s)` is known), is reported at the check's line, not the lemma's first line (one error)
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `out-of-bounds` at the marked line. Twin: lemma_seq_row_line_take_ok.c (the same lemma with `5 <= len(s)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void take_five(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_take(s, 5)) <= 5);  // <- here
})
