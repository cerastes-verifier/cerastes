// expect: error postcondition @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_equal_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/seq_eq_wrong.c, line for line): `+` is not commutative, `==` of the class says so; Pre-registered from record 0074 (Part X), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool commutes(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_ENSURES(r, r)
{
  return a + b == b + a;  // <- here
}
