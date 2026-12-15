// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_places.cpp
// Pins: 0074 item 12 (the result name of class type in an `ensures`): the claim has the operands of `+` swapped, the body does not establish it
// Pre-registered from record 0074 (Part X), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> append(cerastes::seq<int> s, int x)
    CERASTES_ENSURES(r, r == cerastes::seq<int>(x) + s)
{
  return s + cerastes::seq<int>(x);  // <- here
}
