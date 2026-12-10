// expect: error postcondition @ L20
// mode: c23, c++20
// twin: tests/annotations/seq_result_range_used.c
// Pins: 0074 item 4 (strengthened postcondition at the boundary): the elements of `fill(n)` are `signed char`s, so `head` is at most 127, not at most 126
// Pre-registered from record 0074 (Part A), before any run: postcondition at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(signed char) fill(size_t n)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == n)
    CERASTES_DECREASES(n)
{
  return n == 0 ? cerastes_seq_empty(signed char) : cerastes_seq_concat(fill(n - 1), cerastes_seq_of(signed char, 1));
}

CERASTES_PURE int head(size_t n)
    CERASTES_REQUIRES(0 < n)
    CERASTES_ENSURES(r, -128 <= r && r <= 126)
{
  return cerastes_seq_at(fill(n), 0);  // <- here
}
