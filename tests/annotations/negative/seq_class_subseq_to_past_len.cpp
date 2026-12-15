// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq.cpp
// Pins: 0074 item 12 (the row `j <= size()`): `size() == 50`, `i <= 50`, `i <= j <= 51`: `j` may be one past the end, the count `j - i` exceeds the rest of the sequence, the row `n <= size()` of `_take`
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> to_past_len(cerastes::seq<int> s, size_t i, size_t j)
    CERASTES_REQUIRES(i <= 50 && i <= j && j <= 51 && s.size() == 50)
{
  return s.subseq(i, j);  // <- here
}
