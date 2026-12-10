// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 5, 6 and 7: a recursive sequence function, `seq_sum`, measure `cerastes_seq_len(s)`, its `long long` bounds under a stated length bound (the length in a cast and in arithmetic with the bound given), the rows of `_at` (guarded by the length test) and `_drop`, applied to `_concat` and `_of`
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (the port's `seq_sum` shape; twin: negative/seq_sum_wrong_bound.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000000)
    CERASTES_ENSURES(r, -2147483648LL * (long long)cerastes_seq_len(s) <= r && r <= 2147483647LL * (long long)cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

CERASTES_PURE long long sum_both(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_REQUIRES(cerastes_seq_len(a) < 1000 && cerastes_seq_len(b) < 1000)
{
  return seq_sum(cerastes_seq_concat(a, b));
}

void sum_checks(void)
{
  CERASTES_CHECK(seq_sum(cerastes_seq_empty(int)) == 0);
  CERASTES_CHECK(-4294967296LL <= seq_sum(cerastes_seq_of(int, 1, 2)) && seq_sum(cerastes_seq_of(int, 1, 2)) <= 4294967294LL);
}
