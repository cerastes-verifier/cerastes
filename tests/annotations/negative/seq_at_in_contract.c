// expect: error out-of-bounds @ L16
// mode: c23, c++20
// twin: tests/annotations/seq_in_function_contract.c
// Pins: 0074 items 3 and 5: the row of `_at` in a `requires`, at the clause (the element is compared with INT_MAX so that no second error follows from the total prelude)
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the requires line Corrected before its first run (question 160, il-analyst report 3): `tbl` has the `ensures` of its positive twin (seq_in_function_contract.c), on the signature's own line so that no line moves: the row of `at` in a contract's well-formedness fails because the program reads index 3 of a sequence of length 3, not because `tbl`'s value is unknown there
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void) CERASTES_ENSURES(r, r == cerastes_seq_of(int, 5, 6, 7))
{
  return cerastes_seq_of(int, 5, 6, 7);
}

int bad_requires(void)
    CERASTES_REQUIRES(cerastes_seq_at(tbl(), 3) < INT_MAX)  // <- here
{
  return 0;
}
