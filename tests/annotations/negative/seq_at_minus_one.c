// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_at.c
// Pins: 0074 item 5 (the lower bound, exactly one past): `requires(-1 <= i && i < 5 && 5 <= len(s))`: only `i == -1` breaks the row `0 <= i`
// Pre-registered from the report-15c check (the mutation lane found no weakening mutant at the bounds of Part A's own rows), before any run: the program sits EXACTLY one past the bound, so weakening that one comparison of the kept Viper by one makes Silicon verify it (mut/manual/)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_minus(cerastes_seq(int) s, int i)
    CERASTES_REQUIRES(-1 <= i && i < 5 && 5 <= cerastes_seq_len(s))
{
  return cerastes_seq_at(s, i);  // <- here
}
