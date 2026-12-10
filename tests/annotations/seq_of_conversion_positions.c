// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 4: the element conversion row of `_of` outside a `pure` body (an ordinary function's `requires`, a `check`, a loop invariant) holds when the element is in the range of `T` (twins: negative/seq_of_conversion_*_fail.c)
// Pre-registered from audit A (SF3, auditor-report-3, probe p/h1_of_conv_positions.c), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

void in_requires(int x)
    CERASTES_REQUIRES(-128 <= x && x <= 127 && cerastes_seq_at(cerastes_seq_of(signed char, x), 0) == x)
{
  (void)x;
}

void in_check(int x)
    CERASTES_REQUIRES(-128 <= x && x <= 127)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(signed char, x), 0) == x);
  (void)x;
}

int in_invariant(int x)
    CERASTES_REQUIRES(-128 <= x && x <= 127)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_seq_at(cerastes_seq_of(signed char, x), 0) == x)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  (void)x;
  return i;
}
