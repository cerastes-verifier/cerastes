// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_take.c
// Pins: 0074 item 5 (the upper bound, exactly one past): `requires(0 < n && n - 1 <= len(s))`: only `n == len(s) + 1` breaks `n <= len(s)` of `_take`
// Pre-registered from the report-15c check (the mutation lane found no weakening mutant at the bounds of Part A's own rows), before any run: the program sits EXACTLY one past the bound, so weakening that one comparison of the kept Viper by one makes Silicon verify it (mut/manual/)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) take_one_more(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(0 < n && n - 1 <= cerastes_seq_len(s))
{
  return cerastes_seq_take(s, n);  // <- here
}
