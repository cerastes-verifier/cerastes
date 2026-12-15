// expect: verified
// expect: native-ok
// mode: c23, c++20
// The same function with the bound stated: the conversion of the length to size_t holds.
// Derived from tests/annotations/seq_len_return.c.
// tag::source[]
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t length_of(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000)
{
  return cerastes_seq_len(s);
}

void use_length(void)
{
  CERASTES_CHECK(length_of(cerastes_seq_empty(int)) == 0);
}
// end::source[]
