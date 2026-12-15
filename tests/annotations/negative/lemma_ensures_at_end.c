// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_argument_drop.c
// Pins: 0074 items 16 and 18 (the well-formedness rows of a lemma's contract: a sequence operation in the `ensures` needs its own row): `cerastes_seq_at(s, 0)` for a sequence `s` that may be empty, one error reported at the `ensures` clause's own line, the line the user wrote the operation on (the body is empty). Re-expected by the owner's answer to question 1, session 6: before it the row was reported at the lemma's first line, where the macro starts (L11); the row now takes the position of the first operand token the user wrote.
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `out-of-bounds`; its line was the lemma's first line (L11) and is now the `ensures` clause's line (L13), re-expected by the owner's answer to question 1, session 6 (edg-backend report 2). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void first_is_small(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 == 1)
    CERASTES_ENSURES(cerastes_seq_at(s, 0) <= INT_MAX)  // <- here
{
})
