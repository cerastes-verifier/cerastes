// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 5 and 6: the length of a sequence as the count of `_take` and `_drop`: the bound of the row, exact (not an "argument" position with a `conversion` row)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes; if the reader gives `len` as a count a `conversion` row, this is a question-160 finding for the orchestrator (item 6's positions are arithmetic, return, argument, conversion, initializer)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool len_as_count(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_take(a, cerastes_seq_len(a)) == a && cerastes_seq_drop(a, cerastes_seq_len(a)) == cerastes_seq_empty(int) && cerastes_seq_take(cerastes_seq_concat(a, b), cerastes_seq_len(a)) == a && cerastes_seq_drop(cerastes_seq_concat(a, b), cerastes_seq_len(a)) == b;
}
