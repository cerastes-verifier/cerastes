// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the twin of negative/lemma_seq_row_line_requires.c: a first `requires` clause that the sequence is non-empty makes the second clause's `cerastes_seq_at(s, 0)` row provable
// Pre-registered from the owner's answer to question 1 (session 6), before any run: verifies in both modes. UNSURE: that the first clause is assumed when the second clause's row is proved. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void first_is_one(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
    CERASTES_REQUIRES(cerastes_seq_at(s, 0) == 1)
{
})
