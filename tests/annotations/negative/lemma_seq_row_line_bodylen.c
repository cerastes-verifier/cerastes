// expect: error conversion @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_bodylen_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; the row rule of edg-backend report 4 section (4)): the conversion row of a sequence's length (`size_t k = cerastes_seq_len(s);`, the length may not fit in `unsigned long`) in a lemma's BODY is reported at the local's line, not at the lemma's first line (one error)
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `conversion` at the marked line. Twin: lemma_seq_row_line_bodylen_ok.c (the same lemma with `len(s) <= 1000` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void body_len(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 == 1)
{
    size_t k = cerastes_seq_len(s);  // <- here
    CERASTES_CHECK(k == cerastes_seq_len(s));
})
