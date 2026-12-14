// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 15, 16 and 18 (the prefix form of `reverse.c`/`sum_full.c`'s loops, with a lemma): a loop over an array that keeps the prefix `pre` as a ghost sequence and the invariant `acc == seq_sum(pre)`; the lemma `sum_cat(pre, [a[i]])` called in each iteration is the one fact that carries the sum over the append (an array read in a lemma call's argument: the read's rows at the ghost statement's line)
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_sum_prefix_no_call.c). UNSURE: (a) `acc + a[i]`'s overflow row follows from `acc == seq_sum(pre)` and `seq_sum`'s length-guarded bounds (len <= 1000), with no bound conjunct in the invariant (Part B's `pred_seq_loop_sum_dispose.c` needed one: its sequence came from a predicate); (b) the written step `seq_sum([a[i]]) == a[i]`; (c) the array element read inside `cerastes_seq_of` of a lemma call's argument. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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

long long sum_prefix(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && n <= 1000 && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n))
{
  long long acc = 0;
  int i = 0;
  CERASTES_GHOST(cerastes_seq(int) pre = cerastes_seq_empty(int));
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(pre) == i && acc == seq_sum(pre))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_GHOST(sum_cat(pre, cerastes_seq_of(int, a[i])));
    CERASTES_CHECK(seq_sum(cerastes_seq_of(int, a[i])) == a[i]);
    CERASTES_GHOST(pre = cerastes_seq_concat(pre, cerastes_seq_of(int, a[i])));
    acc = acc + a[i];
    i = i + 1;
  }
  CERASTES_CHECK(acc == seq_sum(pre) && cerastes_seq_len(pre) == n);
  return acc;
}
