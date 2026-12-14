// expect: error invariant-preserved @ L36
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_sum_prefix_loop.c
// Pins: 0074 items 15 and 18 (the twin without the call): the invariant `acc == seq_sum(pre)` is not preserved by `pre = pre ++ [a[i]]; acc += a[i]` without the lemma (one error at the invariant's line)
// Pre-registered from record 0074 (Part L), before any run: one error, category `invariant-preserved` at the marked line (the lemma call in the loop body is replaced by a check that holds). UNSURE: the overflow row of `acc + a[i]` is proved from the invariant's equality and the length bound in both programs, so it is not a second error. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_seq_len(pre) == i && acc == seq_sum(pre))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    CERASTES_CHECK(cerastes_seq_len(pre) == i);
    CERASTES_CHECK(seq_sum(cerastes_seq_of(int, a[i])) == a[i]);
    CERASTES_GHOST(pre = cerastes_seq_concat(pre, cerastes_seq_of(int, a[i])));
    acc = acc + a[i];
    i = i + 1;
  }
  CERASTES_CHECK(acc == seq_sum(pre) && cerastes_seq_len(pre) == n);
  return acc;
}
