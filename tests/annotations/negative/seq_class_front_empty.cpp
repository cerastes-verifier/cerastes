// expect: error out-of-bounds @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_front_back.cpp
// Pins: 0074 item 12: `front()` of a sequence that may be empty: the row of `_at(s, 0)`
// Pre-registered from record 0074 (Part X), before any run: one error, `out-of-bounds` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int head(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
{
  return s.front();  // <- here
}
