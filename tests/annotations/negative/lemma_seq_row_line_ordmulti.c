// expect: error out-of-bounds @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_ordmulti_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the lemma-only rule leaves an ORDINARY function alone: a `CERASTES_CHECK` spanning three lines in an ordinary function, its `cerastes_seq_at(s, 0)` operands on the later lines, is reported at the check's first line (one error; it kills a mutant that drops the lemma gate)
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `out-of-bounds` at the marked line. Twin: lemma_seq_row_line_ordmulti_ok.c (the same check over `cerastes_seq_of(int, 3)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

void ord_multi(void)
{
  CERASTES_GHOST(cerastes_seq(int) s = cerastes_seq_empty(int));
  CERASTES_CHECK(cerastes_seq_at(  // <- here
      s,
      0) <= INT_MAX);
}
