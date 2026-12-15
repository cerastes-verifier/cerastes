// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq.cpp
// Pins: 0074 item 12 (the row `i <= j`): `0 <= i, j <= 100 <= size()` with `i` possibly after `j`: the count `j - i` of the `_take` is negative, the row `0 <= n` of `_take`
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line (signed ints: `j - i` does not overflow)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> from_after_to(cerastes::seq<int> s, int i, int j)
    CERASTES_REQUIRES(0 <= i && i <= 100 && 0 <= j && j <= 100 && 100 <= s.size())
{
  return s.subseq(i, j);  // <- here
}
