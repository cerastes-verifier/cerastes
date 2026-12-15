// expect: error postcondition @ L13
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_reverse_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/seq_reverse_wrong.c, line for line): a reverse that drops the head: the result is one shorter than the argument; Pre-registered from record 0074 (Part X), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes::seq<int> seq_reverse(cerastes::seq<int> s)
    CERASTES_ENSURES(r, r.size() == s.size())
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? cerastes::seq<int>() : seq_reverse(s.subseq(1)) + cerastes::seq<int>();  // <- here
}
