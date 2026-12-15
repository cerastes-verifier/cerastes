// expect: error out-of-bounds @ L12
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_clausefallback_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; the row rule of edg-backend report 4 section (4)): a `requires` clause on its own line whose sequence operation has only macro-made operands (`cerastes_seq_empty(int)`, a literal index) but whose clause expression has a written token (`1 == 1 && ... <= 3`) is reported at the clause's line (rule step 3), not at the lemma's first line (one error)
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `out-of-bounds` at the marked line. Twin: lemma_seq_row_line_clausefallback_ok.c (the same clause over `cerastes_seq_of(int, 3)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void clause_fallback(int x)
    CERASTES_REQUIRES(1 == 1 && cerastes_seq_at(cerastes_seq_empty(int), 0) <= 3)  // <- here
{
})
