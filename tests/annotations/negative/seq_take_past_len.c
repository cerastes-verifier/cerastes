// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_take.c
// Pins: 0074 item 5 (the upper bound): `n` is bounded by the length of `s ++ s`, `take(s, n)` needs `n <= len(s)`
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) too_many(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(n <= cerastes_seq_len(cerastes_seq_concat(s, s)))
{
  return cerastes_seq_take(s, n);  // <- here
}
