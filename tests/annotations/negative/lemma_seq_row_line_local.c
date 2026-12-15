// expect: error out-of-bounds @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_local_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6): the row of `cerastes_seq_drop(s, 3)` in the initializer of a lemma's local is reported at the local's own line, not at the lemma's first line (only `1 <= cerastes_seq_len(s)` is known; one error)
// Pre-registered from the owner's answer to question 1 (session 6), before any run: one error, category `out-of-bounds` at the marked line (the local's initializer). Twin: lemma_seq_row_line_local_ok.c (the same lemma with `3 <= cerastes_seq_len(s)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void drop_three(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
{
  cerastes_seq(int) t = cerastes_seq_drop(s, 3);  // <- here
  CERASTES_CHECK(0 <= cerastes_seq_len(t));
})
