// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq.cpp
// Pins: 0074 item 12 (the row `0 <= i`): a signed `i` that may be negative, `i <= j <= 99` and `100 <= size()`: the row of `_drop(s, i)`, one error
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line (the `_drop` row comes first and is assumed after it fails, so the subtraction `j - i` and the `_take` row are not reported). UNSURE: the order of the rows inside `subseq` (see the design report)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> from_negative(cerastes::seq<int> s, int i, int j)
    CERASTES_REQUIRES(i <= j && j <= 99 && 100 <= s.size())
{
  return s.subseq(i, j);  // <- here
}
