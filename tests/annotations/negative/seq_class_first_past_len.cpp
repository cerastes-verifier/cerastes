// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_first_last.cpp
// Pins: 0074 item 12 (`first(n)`, the upper bound): `n` is bounded by the length of `s + s`, `first(n)` needs `n <= size()`
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> too_many(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= (s + s).size())
{
  return s.first(n);  // <- here
}
