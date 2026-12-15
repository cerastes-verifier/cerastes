// expect: error out-of-bounds @ L12
// mode: c23, c++20
// The precondition lets the index equal the length, one past the last element: the row of cerastes_seq_at, 0 <= i < length, fails.
// Derived from tests/annotations/negative/seq_at_weak_pre.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_or(cerastes_seq(int) s, size_t i)
    CERASTES_REQUIRES(i <= cerastes_seq_len(s))
{
  return cerastes_seq_at(s, i);
}
// end::source[]
