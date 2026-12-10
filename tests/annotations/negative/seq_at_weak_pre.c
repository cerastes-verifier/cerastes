// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_at.c
// Pins: 0074 item 5 (a weakened precondition): `requires(i <= len(s))` lets `i == len(s)` through, so the row `i < len(s)` of `cerastes_seq_at` fails (`out-of-bounds`, at the operation)
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_or(cerastes_seq(int) s, size_t i)
    CERASTES_REQUIRES(i <= cerastes_seq_len(s))
{
  return cerastes_seq_at(s, i);  // <- here
}
