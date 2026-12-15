// expect: error postcondition @ L14
// expect: native-ok
// mode: c++20
// twin: tests/annotations/seq_sum_class.cpp
// Pins: 0074 item 12 (the class counterpart of negative/seq_sum_wrong_bound.c, line for line, one extra header line merged into Pins): the upper bound of `seq_sum`'s `ensures` is one too small per element (`2147483646LL`): the postcondition fails at the return, every row still holds; Pre-registered from record 0074 (Part X), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE long long seq_sum(cerastes::seq<int> s)
    CERASTES_REQUIRES(s.size() < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)s.size() <= r && r <= 2147483646LL * (long long)s.size())
    CERASTES_DECREASES(s.size())
{
  return s.size() == 0 ? 0 : s[0] + seq_sum(s.subseq(1));  // <- here
}
