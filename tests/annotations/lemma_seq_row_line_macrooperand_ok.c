// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16: the twin of negative/lemma_seq_row_line_macrooperand.c (the same lemma with `1 <= len(s)` verifies)
// Pre-registered from the edg-backend's report 4 (session 6), before any run: verifies in both modes. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

#define AT_S0 cerastes_seq_at(s, 0)

CERASTES_LEMMA(void macro_at(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
{
  CERASTES_CHECK(AT_S0 <= INT_MAX);
})
