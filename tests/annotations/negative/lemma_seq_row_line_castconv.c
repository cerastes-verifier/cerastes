// expect: error conversion @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_castconv_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; audit Q1 re-read, `conversion_loc`): the front end's `conversion` row around a sequence value in a lemma's contract (the `int` element of `cerastes_seq_at(s, 0)` added to the unsigned length, `the value may not fit in unsigned long` as the element may be negative) is reported at the `ensures` clause's own line, not at the lemma's first line (one error)
// Pre-registered from audit Q1's re-read (session 6), before any run: one error, category `conversion` at the marked line. UNSURE: that the failing postcondition (`<= 100` on the converted sum) is not a second error. Twin: lemma_seq_row_line_castconv_ok.c (the element bounded below by 0 verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void cast_conv(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s) && cerastes_seq_len(s) <= 50)
    CERASTES_REQUIRES(cerastes_seq_at(s, 0) <= 50)
    CERASTES_ENSURES(cerastes_seq_at(s, 0) + cerastes_seq_len(s) <= 100)  // <- here
{
})
