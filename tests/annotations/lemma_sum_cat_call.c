// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 16 and 18 (S60 (d) `s60_d_lemmas.vpr`, `sum_cat`): a recursive lemma over sequences, `seq_sum(a ++ b) == seq_sum(a) + seq_sum(b)` under length bounds, measure the length of `a`, one local (`rest`) and the recursive call as its whole body, no written step; a call `CERASTES_GHOST(sum_cat(a, b))` gives the caller the lemma's `ensures` for two symbolic sequences (the check after it)
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_sum_cat_no_call.c, lemma_sum_cat_precondition.c, lemma_sum_cat_wrong_ensures.c, lemma_sum_cat_no_recursive_call.c). UNSURE: (a) the lemma's contract is well-formed in the emitted `__wf` method (the `+` of `seq_sum` results has no overflow row because the bounds follow from the length requires); (b) `seq_sum`'s total guard (`INT_MAX < len`) never blocks the unfolding here (lengths <= 2); (c) the sequences are GHOST LOCALS of `use_cat` (`a = countdown(n)`, a symbolic-length sequence built by a recursive `pure` function, `b = [2]`): an ordinary function takes no sequence parameter (record 0074 item 1; the edg-backend-l3 probe); a concrete `a` made the no-call twin verify (probed), so `a` has the symbolic length `n`. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

CERASTES_PURE cerastes_seq(int) countdown(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
    CERASTES_ENSURES(r, 0 <= n && cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(int) : cerastes_seq_concat(cerastes_seq_of(int, n), countdown(n - 1));
}

void use_cat([[maybe_unused]] int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
{
  CERASTES_GHOST(cerastes_seq(int) a = countdown(n));
  CERASTES_GHOST(cerastes_seq(int) b = cerastes_seq_of(int, 2));
  CERASTES_GHOST(sum_cat(a, b));
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(a, b)) == seq_sum(a) + seq_sum(b));
}
