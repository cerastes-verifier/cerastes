// expect: error out-of-bounds @ L12
// mode: c23, c++20
// twin: tests/annotations/seq_take.c
// Pins: 0074 item 5 (the lower bound): `requires(n < 5 && 5 <= len(s))` with a signed `n`: the upper row holds, `0 <= n` fails
// Pre-registered from record 0074 (Part A), before any run: out-of-bounds at the return line
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) take_signed(cerastes_seq(int) s, int n)
    CERASTES_REQUIRES(n < 5 && 5 <= cerastes_seq_len(s))
{
  return cerastes_seq_take(s, n);  // <- here
}
