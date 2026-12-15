// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq_tail.cpp
// Pins: 0074 item 12 (`subseq(i)`, the upper half of its row `0 <= i <= size()`): `i` is bounded by the length of `s + s`, so a count past the size reaches `_drop`
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> tail_too_far(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i <= (s + s).size())
{
  return s.subseq(i);  // <- here
}
