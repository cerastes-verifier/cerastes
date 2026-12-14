// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0062 item 8 and 0074 items 16 and 18 (`pure_check_unfold_steps.c`'s written steps held by a lemma, which that test's pin names): the two checks that unfold `sum_to` one element at a time are the body of `sum_to_two`; a caller with a longer range (`reads_range(a, n)`, n >= 2) passes the pointer parameter `a` (a sub-range of length 2, the lemma's `reads_range(a, 2)`) and gets the equation without writing the steps
// Pre-registered from record 0074 (Part L), before any run: verifies in both modes (twins: lemma_unfold_steps_no_call.c, lemma_unfold_steps_missing_step.c). UNSURE: (a) a `reads_range(a, 2)` requires/ensures pair in a lemma whose caller holds a longer range (the 'shorter' range-call shape of `range_call_reads.c`); (b) a pointer argument that is a pointer PARAMETER; (c) the pure function in a lemma's `check` over the lemma's range; (d) `(long long)a[0] + a[1]` avoids the int-overflow row. the first run may correct an expect line by hand (question 160) with the reason written in this header.
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE long long sum_to(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, -2147483648LL * n <= r && r <= 2147483647LL * n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? 0 : sum_to(a, n - 1) + a[n - 1];
}

CERASTES_LEMMA(void sum_to_two(const int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2))
    CERASTES_ENSURES(cerastes_reads_range(a, 2) && sum_to(a, 2) == (long long)a[0] + a[1])
{
  CERASTES_CHECK(sum_to(a, 1) == a[0]);
  CERASTES_CHECK(sum_to(a, 2) == (long long)a[0] + a[1]);
})

long long use_steps(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == (long long)a[0] + a[1])
{
  CERASTES_GHOST(sum_to_two(a));
  CERASTES_CHECK(sum_to(a, 2) == (long long)a[0] + a[1]);
  return (long long)a[0] + a[1];
}
