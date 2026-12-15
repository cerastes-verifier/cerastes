// expect: verified
// expect: native-ok
// mode: c23, c++20
// With an ensures that states the length of tbl() the index 2 is inside it, and the precondition is well formed.
// Derived from tests/annotations/seq_in_function_contract.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == 3)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

int third(void)
    CERASTES_REQUIRES(cerastes_seq_at(tbl(), 2) == 7)
{
  return 7;
}
// end::source[]
