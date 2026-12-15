// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_take_drop_cat_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/seq_take_drop_wrong.c, line for line): the parts in the wrong order (`subseq(n) + first(n)` is not the sequence); Pre-registered from record 0074 (Part X), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool wrong_order(cerastes::seq<int> s, size_t n)
    CERASTES_REQUIRES(n <= s.size())
    CERASTES_ENSURES(r, r)
{
  return s.subseq(n) + s.first(n) == s;  // <- here
}
