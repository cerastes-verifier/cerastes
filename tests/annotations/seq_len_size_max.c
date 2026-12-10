// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 6 (the length's upper bound, exact): under `requires(len(s) == SIZE_MAX)` the length is returned as a `size_t` and is `SIZE_MAX`: the row "fits size_t" holds at the boundary (its twin: negative/seq_len_one_past_size_max.c)
// Pre-registered from the report-15d check (the length upper bound exactly: `len == SIZE_MAX` is the last length that fits size_t, SIZE_MAX + 1 is exactly one past), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>

CERASTES_PURE size_t at_max(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) == SIZE_MAX)
    CERASTES_ENSURES(r, r == SIZE_MAX)
{
  return cerastes_seq_len(s);
}
