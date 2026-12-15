// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_macrooperand_ok.c
// Pins: 0074 item 16 (the owner's answer to question 1, session 6; the row rule of edg-backend report 4 section (4)): an operand that is a token of a user macro's body (`#define AT_S0 cerastes_seq_at(s, 0)`, used in a lemma body check) is never an anchor: the row is reported at the lemma's first line, not at the `#define` line (one error; audit Q1's b1.c)
// Pre-registered from the edg-backend's report 4 and audit Q1's findings (session 6), before any run: one error, category `out-of-bounds` at the marked line. Twin: lemma_seq_row_line_macrooperand_ok.c (the same lemma with `1 <= len(s)` verifies). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

#define AT_S0 cerastes_seq_at(s, 0)

CERASTES_LEMMA(void macro_at(cerastes_seq(int) s)  // <- here
    CERASTES_REQUIRES(1 == 1)
{
  CERASTES_CHECK(AT_S0 <= INT_MAX);
})
