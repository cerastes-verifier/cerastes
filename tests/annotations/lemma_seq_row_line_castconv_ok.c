// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16: the twin of negative/lemma_seq_row_line_castconv.c (the same lemma with `0 <= cerastes_seq_at(s, 0)`, so the sum fits in unsigned long and the `ensures` holds)
// Pre-registered from audit Q1's re-read (session 6), before any run: verifies in both modes. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void cast_conv(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s) && cerastes_seq_len(s) <= 50)
    CERASTES_REQUIRES(0 <= cerastes_seq_at(s, 0) && cerastes_seq_at(s, 0) <= 50)
    CERASTES_ENSURES(cerastes_seq_at(s, 0) + cerastes_seq_len(s) <= 100)
{
})
