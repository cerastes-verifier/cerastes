// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16: the twin of negative/lemma_seq_row_line_bodylimit.c (the same check over `cerastes_seq_of(int, 3)` verifies)
// Pre-registered from the edg-backend's report 4 (session 6), before any run: verifies in both modes. UNSURE: that the prelude proves the first element of a one-element sequence. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void body_limit(int x)
    CERASTES_REQUIRES(1 == 1)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 3), 0) <= 3);
})
