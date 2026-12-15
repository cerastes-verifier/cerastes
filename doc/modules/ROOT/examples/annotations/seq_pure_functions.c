// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pure functions that return a sequence: a recursive one over a sequence, and one from a range of an array.
// Derived from tests/annotations/seq_reverse.c and seq_range_to_seq.c.
#include <cerastes.h>
#include <stddef.h>

// tag::reverse[]
CERASTES_PURE cerastes_seq(int) seq_reverse(cerastes_seq(int) s)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == cerastes_seq_len(s))
    CERASTES_DECREASES(cerastes_seq_len(s))
{
  return cerastes_seq_len(s) == 0 ? cerastes_seq_empty(int) : cerastes_seq_concat(seq_reverse(cerastes_seq_drop(s, 1)), cerastes_seq_of(int, cerastes_seq_at(s, 0)));
}

CERASTES_PURE bool reverse_of_empty(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) == 0)
    CERASTES_ENSURES(r, r)
{
  return seq_reverse(s) == cerastes_seq_empty(int);
}
// end::reverse[]

// tag::range[]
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
// end::range[]
