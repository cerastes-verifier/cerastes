// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 6, a conversion: `(unsigned long long)cerastes_seq_len(s)` gets the `conversion` row, discharged by the stated bound
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes (twin: negative/seq_len_cast_unbounded.c)
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE unsigned long long wide(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) < 1000)
{
  return (unsigned long long)cerastes_seq_len(s);
}

void use_wide(void)
{
  CERASTES_CHECK(wide(cerastes_seq_empty(int)) == 0);
}
