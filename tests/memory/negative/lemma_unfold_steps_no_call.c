// expect: error check @ L31
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/lemma_unfold_steps.c
// Pins: 0062 item 8 (S46 (d)'s recorded limit: a value over known elements needs one written step per element) and 0074 item 18: without the lemma's steps `sum_to(a, 2) == a[0] + a[1]` fails at the caller's `check` (one error)
// Pre-registered from record 0074 (Part L), before any run: one error, category `check` at the marked line (the lemma call is replaced by a check: the value over two elements needs the written step for one). UNSURE: that the limit holds for a symbolic range (as the pin of `pure_check_unfold_steps.c` says for a local array); if Silicon proves it unaided, the twin must be strengthened (a 3-element sum), not the expectation edited. the first run may correct an expect line by hand (question 160) with the reason written in this header.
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
  CERASTES_CHECK(n >= 2);
  CERASTES_CHECK(sum_to(a, 2) == (long long)a[0] + a[1]);  // <- here
  return (long long)a[0] + a[1];
}
