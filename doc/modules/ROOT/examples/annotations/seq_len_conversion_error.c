// expect: error conversion @ L11
// mode: c23, c++20
// The length is a mathematical integer; as a size_t it needs a stated bound, and this function states none.
// Derived from tests/annotations/negative/seq_len_return_unbounded.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t length_of(cerastes_seq(int) s)
{
  return cerastes_seq_len(s);
}

void use_length(void)
{
  CERASTES_CHECK(length_of(cerastes_seq_empty(int)) == 0);
}
// end::source[]
