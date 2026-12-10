// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 6, a `return`: `return cerastes_seq_len(s);` gets the `conversion` row, discharged by the stated bound
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (twin: negative/seq_len_return_unbounded.c)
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
