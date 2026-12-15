// expect: error out-of-bounds @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_requires_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the well-formedness row of a sequence operation in a lemma's `requires` is reported at the line the user wrote it, here the `requires` clause on its own line below `CERASTES_LEMMA(`, not at the lemma's first line: `cerastes_seq_at(s, 0)` for a sequence `s` that may be empty (one error, the body is empty)
// Pre-registered from the owner's answer to question 1 (session 6), before any run: one error, category `out-of-bounds` at the marked line (the `requires` clause). Twin: lemma_seq_row_line_requires_ok.c (the same lemma with a `requires` that the sequence is non-empty verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void first_is_one(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_at(s, 0) == 1)  // <- here
{
})
