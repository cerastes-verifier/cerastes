// expect: error postcondition @ L12
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_equal_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/seq_neq_wrong.c, line for line): `!=` of the class against an equal sequence (itself plus the empty one) is false; Pre-registered from record 0074 (Part X), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool differs(cerastes::seq<int> a)
    CERASTES_ENSURES(r, r)
{
  return a != a + cerastes::seq<int>();  // <- here
}
