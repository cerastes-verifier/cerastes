// expect: verified
// expect: native-ok
// mode: c23, c++20
// seq_sum is written total, and Silicon unfolds it once per application: each check below is a written step, the first one for the second.
// Derived from tests/memory/verifast/sum_full.c (its main).
// tag::source[]
#include <cerastes.h>
#include <limits.h>

// tag::sum[]
CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}
// end::sum[]

// tag::steps[]
void sum_steps(void)
{
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int))) == 10);
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(cerastes_seq_of(int, 20), cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_empty(int)))) == 30);
}
// end::steps[]
// end::source[]
