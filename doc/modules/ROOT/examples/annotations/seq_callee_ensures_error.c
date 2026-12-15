// expect: error out-of-bounds @ L15
// mode: c23, c++20
// In a contract a pure function's value is known only through its ensures: tbl states nothing, so the index 2 may be outside tbl().
// Derived from tests/annotations/negative/seq_at_in_contract.c and seq_in_function_contract.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

int third(void)
    CERASTES_REQUIRES(cerastes_seq_at(tbl(), 2) == 7)
{
  return 7;
}
// end::source[]
