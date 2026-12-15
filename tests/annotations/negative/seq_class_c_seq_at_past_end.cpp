// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_c_seq_macros.cpp
// Pins: 0074 item 12 (the `c_seq()` route into `cerastes_seq_at`): `requires(i <= s.size())` lets `i == size()` through, so the row `i < len` of the C operation fails at the macro's line, as it does for `s[i]`
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_past_end(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i <= s.size())
{
  return cerastes_seq_at(s.c_seq(), i);  // <- here
}
