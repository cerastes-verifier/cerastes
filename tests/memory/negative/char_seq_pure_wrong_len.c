// expect: error postcondition @ L13
// mode: c23, c++20
// twin: tests/memory/char_seq_pure.c
// Pins: 0074 item 7 (tests/annotations/negative/seq_range_wrong_len.c): the range function forgets the last element, so the sequence has n - 1 elements
// Pre-registered from record 0075 item 1 (Part A), before any run: postcondition at the return line (the category 0074 gives the ensures of a pure function: the first run says)
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE cerastes_seq(unsigned char) seq_of_range_u(const unsigned char *a, int n)
    CERASTES_REQUIRES(0 <= n && cerastes_reads_range(a, n))
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(unsigned char) : seq_of_range_u(a, n - 1);  // <- here
}
