// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_index.cpp
// Pins: 0074 item 12 (the lower bound of `operator[]`): `requires(i < 5 && 5 <= s.size())` with a signed `i`: the upper row holds, the row `0 <= i` fails
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_signed(cerastes::seq<int> s, int i)
    CERASTES_REQUIRES(i < 5 && 5 <= s.size())
{
  return s[i];  // <- here
}
