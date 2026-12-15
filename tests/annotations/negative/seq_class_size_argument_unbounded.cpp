// expect: error conversion @ L17
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_size_arith.cpp
// Pins: 0074 items 6 and 12: `identity(s.size())` passes the length as an argument, not an exact position: the `conversion` row, unbounded
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t identity(size_t n)
{
  return n;
}

CERASTES_PURE size_t as_argument(cerastes::seq<int> s)
{
  return identity(s.size());  // <- here
}

void use_as_argument(void)
{
  CERASTES_CHECK(as_argument(cerastes::seq<int>(7)) == 1);
}
