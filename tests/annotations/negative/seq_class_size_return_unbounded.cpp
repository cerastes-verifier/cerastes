// expect: error conversion @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_size_arith.cpp
// Pins: 0074 items 6 and 12: `return s.size();` is not an exact position: the `conversion` row, unbounded
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t as_result(cerastes::seq<int> s)
{
  return s.size();  // <- here
}

void use_as_result(void)
{
  CERASTES_CHECK(as_result(cerastes::seq<int>(7)) == 1);
}
