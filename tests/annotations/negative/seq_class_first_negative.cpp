// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_first_last.cpp
// Pins: 0074 item 12 (`first(n)`, the lower bound): `requires(n < 5 && 5 <= s.size())` with a signed `n`: the upper row holds, `0 <= n` fails
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> first_signed(cerastes::seq<int> s, int n)
    CERASTES_REQUIRES(n < 5 && 5 <= s.size())
{
  return s.first(n);  // <- here
}
