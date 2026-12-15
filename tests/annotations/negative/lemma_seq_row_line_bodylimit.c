// expect: error out-of-bounds @ L11
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_bodylimit_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; the row rule of edg-backend report 4 section (4)): a listed limit: a lemma BODY check whose sequence operation has only macro-made operands (`cerastes_seq_at(cerastes_seq_empty(int), 0)`) has no written anchor and no clause, so its row is reported at the lemma's first line (one error); this pins a listed limit of record 0074 item 16
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `out-of-bounds` at the marked line. Twin: lemma_seq_row_line_bodylimit_ok.c (the same check over `cerastes_seq_of(int, 3)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void body_limit(int x)  // <- here
    CERASTES_REQUIRES(1 == 1)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_empty(int), 0) <= 3);
})
