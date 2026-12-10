// expect: error conversion @ L12
// expect: error postcondition @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_of_boundaries.c
// Pins: 0074 item 4 (the upper limit of an unsigned element, exactly one past): `cerastes_seq_of(unsigned char, 256)`; two errors at the line as seq_of_out_of_range.c
// Pre-registered from the report-15c check (the mutation lane found no weakening mutant at the bounds of Part A's own rows), before any run: the program sits EXACTLY one past the bound, so weakening that one comparison of the kept Viper by one makes Silicon verify it (mut/manual/)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(unsigned char) too_big_u(void)
{
  return cerastes_seq_of(unsigned char, 256);  // <- here
}

void use_too_big_u(void)
    CERASTES_REQUIRES(cerastes_seq_len(too_big_u()) < 10)
{
}
