// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_class_c_seq_macros.cpp
// Pins: 0074 item 12 (the `c_seq()` route into `cerastes_seq_concat`): the operands are concatenated in the order written, `ensures r == b + a` is not that (unless the two are equal)
// Pre-registered from record 0074 (Part X), before any run: one error, `postcondition` at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> concat_swapped(cerastes::seq<int> a, cerastes::seq<int> b)
    CERASTES_ENSURES(r, r == b + a)
{
  return cerastes_seq_concat(a.c_seq(), b.c_seq());  // <- here
}
