// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 15, 16 and 18 (S60 (d) `fill_ones`): a ghost sequence local assigned in a loop and named in its invariant (`seq_sum(g) == i`), with a call of `sum_cat(g, [1])` in every iteration (a lemma call directly in a loop body's block); the written step `seq_sum([1]) == 1` (one unfolding of the function) beside the call
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_call_each_iteration_no_call.c). UNSURE: (a) whether `check(seq_sum(cerastes_seq_of(int, 1)) == 1)` is provable as a written step (S60's fixture asserts it before the assignment; it is the only step beyond the call); (b) the loop does not become a predicate loop (the lemma's contract holds no instance). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

void fill_ones(int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000)
{
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) g = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(g) == i && seq_sum(g) == i)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(sum_cat(g, cerastes_seq_of(int, 1)));
    CERASTES_CHECK(seq_sum(cerastes_seq_of(int, 1)) == 1);
    CERASTES_GHOST(g = cerastes_seq_concat(g, cerastes_seq_of(int, 1)));
    i = i + 1;
  }
  CERASTES_CHECK(seq_sum(g) == n);
}
