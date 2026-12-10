// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_drop.c
// Pins: 0074 item 5 (the upper bound): as seq_take_past_len.c for `_drop`
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) too_many(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(cerastes_seq_concat(s, s)))
{
  return cerastes_seq_drop(s, n);  // <- here
}
