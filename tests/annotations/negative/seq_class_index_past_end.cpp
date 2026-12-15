// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_index.cpp
// Pins: 0074 item 12 (a weakened precondition): `requires(i <= s.size())` lets `i == size()` through, so the row `i < size()` of `operator[]` fails
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_or(cerastes::seq<int> s, size_t i)
    CERASTES_REQUIRES(i <= s.size())
{
  return s[i];  // <- here
}
