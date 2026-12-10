// expect: error conversion @ L13
// mode: c23, c++20
// twin: tests/annotations/seq_len_size_max.c
// Pins: 0074 item 6 (the length's upper bound, exactly one past): under `requires(len(s) == SIZE_MAX)`, `len(concat(s, of(int, 1)))` is `SIZE_MAX + 1`: the row "fits size_t" fails at the return
// Pre-registered from the report-15d check (the length upper bound exactly: `len == SIZE_MAX` is the last length that fits size_t, SIZE_MAX + 1 is exactly one past), before any run
#include <cerastes.h>
#include <stddef.h>
#include <stdint.h>

CERASTES_PURE size_t one_past(cerastes_seq(int) s)
    CERASTES_REQUIRES(cerastes_seq_len(s) == SIZE_MAX)
{
  return cerastes_seq_len(cerastes_seq_concat(s, cerastes_seq_of(int, 1)));  // <- here
}
