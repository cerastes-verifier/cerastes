// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 16 (calls of lemmas defined before it, a lemma with no `decreases` since it calls no lemma recursively): `sum_cat3` calls `sum_cat` twice, the second on the first's concatenation (the length bounds 500 + 500 keep the second call's requires), and the `ensures` follows from the two facts
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_calls_earlier_no_second_call.c). UNSURE: (a) no `decreases` is needed (the lemma calls only an earlier lemma, which is not recursion: a `decreases` there would be wrong or unused); (b) the row of the second call (`len(a ++ b) <= 1000`) is proved from the requires. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE long long seq_sum(cerastes_seq(int) s)
    CERASTES_ENSURES(r, INT_MAX < cerastes_seq_len(s) || ((long long)INT_MIN * (long long)cerastes_seq_len(s) <= r && r <= (long long)INT_MAX * (long long)cerastes_seq_len(s)))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return (cerastes_seq_len(s) == 0 || INT_MAX < cerastes_seq_len(s)) ? 0 : cerastes_seq_at(s, 0) + seq_sum(cerastes_seq_drop(s, 1));
}

CERASTES_LEMMA(void sum_cat(cerastes_seq(int) a, cerastes_seq(int) b)
    CERASTES_REQUIRES(cerastes_seq_len(a) <= 1000 && cerastes_seq_len(b) <= 1000)
    CERASTES_ENSURES(seq_sum(cerastes_seq_concat(a, b)) == seq_sum(a) + seq_sum(b))
    CERASTES_DECREASES(cerastes_seq_len(a))
{
  if (cerastes_seq_len(a) != 0) {
    cerastes_seq(int) rest = cerastes_seq_drop(a, 1);
    sum_cat(rest, b);
  }
})

CERASTES_LEMMA(void sum_cat3(cerastes_seq(int) a, cerastes_seq(int) b, cerastes_seq(int) c)
    CERASTES_REQUIRES(cerastes_seq_len(a) <= 500 && cerastes_seq_len(b) <= 500 && cerastes_seq_len(c) <= 1000)
    CERASTES_ENSURES(seq_sum(cerastes_seq_concat(cerastes_seq_concat(a, b), c)) == seq_sum(a) + seq_sum(b) + seq_sum(c))
{
  sum_cat(a, b);
  sum_cat(cerastes_seq_concat(a, b), c);
})
