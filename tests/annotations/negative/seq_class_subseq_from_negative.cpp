// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_subseq_tail.cpp
// Pins: 0074 item 12 (`subseq(i)`, the lower half of its row `0 <= i <= size()`): a signed `i` below 3 and `3 <= size()`, the upper half holds and `0 <= i` fails
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> tail_negative(cerastes::seq<int> s, int i)
    CERASTES_REQUIRES(i < 3 && 3 <= s.size())
{
  return s.subseq(i);  // <- here
}
