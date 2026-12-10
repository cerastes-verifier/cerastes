// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 6, arithmetic: `cerastes_seq_len(s) / 2` gets a `conversion` row ("the length fits size_t"), discharged by the stated bound `len(s) < 1000`
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (the twin without the `requires` is negative/seq_len_arith_unbounded.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE size_t half(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000)
{
  return cerastes_seq_len(s) / 2;
}

void use_half(void)
{
  CERASTES_CHECK(half(cerastes_seq_empty(int)) == 0);
}
