// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_drop.c
// Pins: 0074 item 5 (the lower bound, exactly one past): as seq_take_minus_one.c for `_drop`
// Pre-registered from the report-15c check (the mutation lane found no weakening mutant at the bounds of Part A's own rows), before any run: the program sits EXACTLY one past the bound, so weakening that one comparison of the kept Viper by one makes Silicon verify it (mut/manual/)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) drop_minus(cerastes_seq(int) s, int n)
    CERASTES_REQUIRES(-1 <= n && n < 5 && 5 <= cerastes_seq_len(s))
{
  return cerastes_seq_drop(s, n);  // <- here
}
