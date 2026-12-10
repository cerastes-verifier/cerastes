// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/annotations/seq_range_to_seq.c
// Pins: 0074 item 7: the range function forgets the last element (it returns the sequence of the first `n - 1`)
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(long long) seq_of_range(const int *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(long long) : seq_of_range(a, n - 1);  // <- here
}
