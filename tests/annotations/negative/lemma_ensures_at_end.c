// expect: error out-of-bounds @ L11
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_seq_argument_drop.c
// Pins today's position: a sequence operation's row in a lemma's contract is reported at the lemma's first line, a listed limit of record 0074 item 16; a fix moves this line. Pins: 0074 items 16 and 18 (the well-formedness rows of a lemma's contract: a sequence operation in the `ensures` needs its own row): `cerastes_seq_at(s, 0)` for a sequence `s` that may be empty (one error, reported at the lemma's first line, where the macro starts, not at the `ensures` line: the map's row for `at` and `drop` in a contract carries the position of the declaration, as the rows of `lemma_loop_sum_dispose_no_call.c`'s `nodes_unroll` do; the body is empty)
// Pre-registered from record 0074 (Part L), mutation lane (test-mutator-mut, before any run): one error, category `out-of-bounds` at the marked line (the lemma's first line: its `ensures` row has that position). the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_LEMMA(void first_is_small(cerastes_seq(int) s)  // <- here
    CERASTES_REQUIRES(1 == 1)
    CERASTES_ENSURES(cerastes_seq_at(s, 0) <= INT_MAX)
{
})
