// expect: error out-of-bounds @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_drop.c
// Pins: 0074 item 12 (the class counterpart of negative/seq_drop_past_len.c, line for line): `s.subseq(n)` is the class's `cerastes_seq_drop(s, n)`; `n` is bounded by the length of `s + s`, so the upper half of its row `0 <= n <= size()` fails, one error; Pre-registered from record 0074 (Part X), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> too_many(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= (s + s).size())
{
  return s.subseq(n);  // <- here
}
