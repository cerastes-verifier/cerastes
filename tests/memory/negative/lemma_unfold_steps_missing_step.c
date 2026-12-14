// expect: error check @ L23
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_unfold_steps.c
// Pins: 0062 item 8 and 0074 item 18 (the body of a lemma is verified: a `check` in it is a row of its own): the second step fails without the first (one error, at that `check` inside the lemma's body)
// Pre-registered from record 0074 (Part L), before any run: one error, category `check` at the marked line (the first written step (`sum_to(a, 1) == a[0]`) in the lemma's body is replaced by a trivial check; the lemma's `ensures` and the caller's check no longer state the sum, so the lemma's second step is the only claim). UNSURE: as the twin above, the limit; `check(a[0] <= 2147483647)` is a true step that frames the read. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  CERASTES_CHECK(a[0] <= 2147483647);
  CERASTES_CHECK(sum_to(a, 2) == (long long)a[0] + a[1]);  // <- here
})

long long use_steps(const int *a, [[maybe_unused]] int n)
    CERASTES_REQUIRES(2 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == (long long)a[0] + a[1])
{
  CERASTES_GHOST(sum_to_two(a));
  CERASTES_CHECK(n >= 2);
  return (long long)a[0] + a[1];
}
