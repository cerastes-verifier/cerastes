// expect: error overflow @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_castconv_ok.c
// Pins: 0074 items 6 and 12 (Part X mutation lane, session 6, record 0067 item 10): the twin of lemma_seq_row_line_castconv.c on the third row: the element is non-negative, the length is bounded by the type's maximum, so both `conversion` rows hold and the sum `at(s, 0) + len(s)` may exceed `unsigned long` (`overflow`), at the `ensures` line
// Pre-registered from the mutation lane's owed list (session 6), before any run: one error, category `overflow` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void cast_sum(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s) && cerastes_seq_len(s) <= 18446744073709551615ULL)
    CERASTES_REQUIRES(0 <= cerastes_seq_at(s, 0))
    CERASTES_ENSURES(1 <= cerastes_seq_at(s, 0) + cerastes_seq_len(s))  // <- here
{
})
