// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_at.c
// Pins: 0074 item 5 (the lower bound): `requires(i < 5 && 5 <= len(s))` with a signed `i`: the upper row holds, the row `0 <= i` fails
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_signed(cerastes_seq(int) s, int i)
    CERASTES_REQUIRES(i < 5 && 5 <= cerastes_seq_len(s))
{
  return cerastes_seq_at(s, i);  // <- here
}
