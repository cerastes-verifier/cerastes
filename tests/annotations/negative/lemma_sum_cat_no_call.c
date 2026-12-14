// expect: error check @ L43
// expect: native-ok
// mode: c23, c++20
// twin: tests/annotations/lemma_sum_cat_call.c
// Pins: 0074 item 18 (a call gives the caller the lemma's `ensures`): without the call the `check` of the inductive fact fails (one error at the `check`)
// Pre-registered from record 0074 (Part L), before any run: one error, category `check` at the marked line (the lemma call is replaced by a check that holds, so the fact `seq_sum(a ++ b) == ...` for symbolic sequences is unknown). the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_CHECK(cerastes_seq_len(a) <= 1000);
  CERASTES_CHECK(seq_sum(cerastes_seq_concat(a, b)) == seq_sum(a) + seq_sum(b));  // <- here
}
