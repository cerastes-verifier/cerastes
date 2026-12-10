// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/annotations/seq_sum.c
// Pins: 0074 items 6 and 7: the upper bound of `seq_sum`'s `ensures` is one too small per element (`2147483646LL`): the postcondition fails (the lower bound and every row still hold)
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)cerastes_seq_len(s) <= r && r <= 2147483646LL * (long long)cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));  // <- here
}
