// expect: error conversion @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_row_line_castconv_ok.c
// Pins: 0074 items 6 and 12 (Part X mutation lane, session 6, record 0067 item 10): the twin of lemma_seq_row_line_castconv.c on the other conversion side: the element is zero (`at(s, 0) == 0`) and the length is not bounded, so the length's own `conversion` row (`the length of the sequence may not fit in unsigned long`) is the first failing row, at the `ensures` line, where castconv's element row came first
// Pre-registered from the mutation lane's owed list (session 6), before any run: one error, category `conversion` at the marked line. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void cast_len(cerastes_seq(int) s)
    CERASTES_REQUIRES(1 <= cerastes_seq_len(s))
    CERASTES_REQUIRES(cerastes_seq_at(s, 0) == 0)
    CERASTES_ENSURES(1 <= cerastes_seq_at(s, 0) + cerastes_seq_len(s))  // <- here
{
})
