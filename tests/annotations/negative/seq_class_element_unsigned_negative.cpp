// expect: error conversion @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_construct.cpp
// Pins: 0074 item 12 (the element constructor over `unsigned`): `cerastes::seq<unsigned>(-1)` is an element below the range of `unsigned`: the `conversion` row, at the `check`
// Pre-registered from record 0074 (Part X), before any run: one error, `conversion` at the check line
#include <cerastes.h>
#include <stddef.h>

void unsigned_negative(void)
{
  CERASTES_CHECK(cerastes::seq<unsigned>(-1).size() == 1);  // <- here
}
