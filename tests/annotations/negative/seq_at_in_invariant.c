// expect: error out-of-bounds @ L18
// mode: c23, c++20
// twin: tests/annotations/seq_in_loop_invariant.c
// Pins: 0074 items 3 and 5: the row of `_at` in a loop invariant, at the clause (index 3 of a three-element table); one error although the invariant is checked on entry and at the back edge: the row is a well-formedness check of the clause (question 160 if two)
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the invariant line
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

int run(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_seq_at(tbl(), 3) < INT_MAX)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return i;
}
