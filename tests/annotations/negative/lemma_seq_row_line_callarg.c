// expect: error out-of-bounds @ L19
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_callarg_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; the row rule of edg-backend report 4 section (4)): a sequence operation in the argument of a lemma call inside a lemma's body, `need_any(cerastes_seq_drop(s, 3))` with a too short `s`, is reported at the call's line (one error; `need_any`'s `requires` always holds)
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `out-of-bounds` at the marked line. Twin: lemma_seq_row_line_callarg_ok.c (the same lemmas with `3 <= len(s)` verify). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void need_any(cerastes_seq(int) t)
    CERASTES_REQUIRES(1 == 1)
{
})

CERASTES_LEMMA(void caller(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
{
  need_any(cerastes_seq_drop(s, 3));  // <- here
})
