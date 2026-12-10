// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_drop.c
// Pins: 0074 item 5 (the lower bound): as seq_take_negative.c for `_drop`
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) drop_signed(cerastes_seq(int) s, int n)
    CERASTES_REQUIRES(n < 5 && 5 <= cerastes_seq_len(s))
{
  return cerastes_seq_drop(s, n);  // <- here
}
