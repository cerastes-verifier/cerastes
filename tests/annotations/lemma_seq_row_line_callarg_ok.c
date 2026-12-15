// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16: the twin of negative/lemma_seq_row_line_callarg.c (the same lemmas with `3 <= len(s)` verify)
// Pre-registered from the edg-backend's report 4 (session 6), before any run: verifies in both modes. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void need_any(cerastes_seq(int) t)
    CERASTES_REQUIRES(1 == 1)
{
})

CERASTES_LEMMA(void caller(cerastes_seq(int) s)
    CERASTES_REQUIRES(3 <= cerastes_seq_len(s))
{
  need_any(cerastes_seq_drop(s, 3));
})
