// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 2 (`cerastes_seq_empty(T)`): the length of the empty sequence is 0; a sequence of length 0 is the empty one (`==`, `_take(s, 0)`, `_drop(s, 0)`)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes: a general fact is the `ensures` of a bool `pure` function, a concrete one a `check`
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool empty_facts(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) == 0)
    CERASTES_ENSURES(r, r)
{
  return s == cerastes_seq_empty(int) && s == cerastes_seq_take(s, 0) && cerastes_seq_drop(s, 0) == cerastes_seq_empty(int);
}

void empty_concrete(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_empty(int)) == 0);
  CERASTES_CHECK(cerastes_seq_take(cerastes_seq_empty(int), 0) == cerastes_seq_empty(int));
  CERASTES_CHECK(cerastes_seq_concat(cerastes_seq_empty(int), cerastes_seq_empty(int)) == cerastes_seq_empty(int));
}
