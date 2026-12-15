// expect: error conversion @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_size_arith.cpp
// Pins: 0074 items 6 and 12: `s.size() / 2` needs "the length fits size_t"; with no `requires` it is a false alarm by design
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t half(cerastes::seq<int> s)
{
  return s.size() / 2;  // <- here
}

void use_half(void)
{
  CERASTES_CHECK(half(cerastes::seq<int>()) == 0);
}
