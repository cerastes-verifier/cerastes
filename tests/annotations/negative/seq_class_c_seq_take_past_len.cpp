// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_c_seq_macros.cpp
// Pins: 0074 item 12 (the `c_seq()` route into `cerastes_seq_take`): `n` is bounded by the length of `s + s`, `take` needs `n <= len(s)` (the class twin of seq_take_past_len.c)
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> take_too_many(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= (s + s).size())
{
  return cerastes_seq_take(s.c_seq(), n);  // <- here
}
