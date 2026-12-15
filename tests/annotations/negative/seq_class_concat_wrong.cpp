// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_concat.cpp
// Pins: 0074 item 12 (`operator+`): the first `b.size()` elements of a sum are not its left operand (unless the sizes agree)
// Pre-registered from record 0074 (Part X), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool wrong_part(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_ENSURES(r, r)
{
  return (a + b).first(b.size()) == a;  // <- here
}
