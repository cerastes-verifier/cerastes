// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16: the twin of negative/lemma_seq_row_line_bodylen.c (the same lemma with `len(s) <= 1000` verifies)
// Pre-registered from the edg-backend's report 4 (session 6), before any run: verifies in both modes. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void body_len(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) <= 1000)
{
    size_t k = cerastes_seq_len(s);
    CERASTES_CHECK(k == cerastes_seq_len(s));
})
