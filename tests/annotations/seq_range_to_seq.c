// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 7 (M4.6's consumer): a `pure` function from a range to a sequence: `E` reads `a[n - 1]` of a range parameter and builds a sequence, measure `n`, `len(r) == n`
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (twins: negative/seq_range_wrong_len.c, seq_range_narrowing.c); no element fact is written (a concrete fact about a recursive function needs steps)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(long long) seq_of_range(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(long long) : cerastes_seq_concat(seq_of_range(a, n - 1), cerastes_seq_of(long long, a[n - 1]));
}

int range_length(const int *a, int n)
    CERASTES_REQUIRES(0 < n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_reads_range(a, n) && r == n)
{
  (void)a;
  CERASTES_CHECK(cerastes_seq_len(seq_of_range(a, n)) == n);
  return n;
}
