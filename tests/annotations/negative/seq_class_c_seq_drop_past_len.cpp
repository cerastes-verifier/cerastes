// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_c_seq_macros.cpp
// Pins: 0074 item 12 (the `c_seq()` route into `cerastes_seq_drop`): `n` is bounded by the length of `s + s`, `drop` needs `n <= len(s)` (the class twin of seq_drop_past_len.c)
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> drop_too_many(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= (s + s).size())
{
  return cerastes_seq_drop(s.c_seq(), n);  // <- here
}
