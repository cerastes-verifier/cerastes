// expect: error conversion @ L12
// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_of_boundaries.c
// Pins: 0074 item 4 (the lower limit, exactly one past): `cerastes_seq_of(signed char, -129)`; as seq_of_out_of_range.c one cause gives the element's `conversion` row and the implied `ensures` (`postcondition`) at the line
// Pre-registered from the report-15c check (the mutation lane found no weakening mutant at the bounds of Part A's own rows), before any run: the program sits EXACTLY one past the bound, so weakening that one comparison of the kept Viper by one makes Silicon verify it (mut/manual/)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(signed char) too_small(void)
{
  return cerastes_seq_of(signed char, -129);  // <- here
}

void use_too_small(void)
    CERASTES_REQUIRES(cerastes_seq_len(too_small()) < 10)
{
}
