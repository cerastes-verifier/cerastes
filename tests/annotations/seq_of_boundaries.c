// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 4: `cerastes_seq_of` elements at the limits of `T` need no `conversion` error: signed char -128 and 127, unsigned char 0 and 255, int, unsigned, long long
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(signed char) small(void)
{
  return cerastes_seq_of(signed char, -128, 127);
}

CERASTES_PURE cerastes_seq(unsigned char) bytes(void)
{
  return cerastes_seq_of(unsigned char, 0, 255);
}

CERASTES_PURE cerastes_seq(int) ints(void)
{
  return cerastes_seq_of(int, INT_MIN, INT_MAX);
}

CERASTES_PURE cerastes_seq(unsigned) unsigneds(void)
{
  return cerastes_seq_of(unsigned, 0, UINT_MAX);
}

CERASTES_PURE cerastes_seq(long long) longs(void)
{
  return cerastes_seq_of(long long, LLONG_MIN, LLONG_MAX);
}

void use_boundaries(void)
{
  CERASTES_CHECK(cerastes_seq_len(small()) == 2 && cerastes_seq_len(bytes()) == 2 && cerastes_seq_len(ints()) == 2);
  CERASTES_CHECK(cerastes_seq_len(unsigneds()) == 2 && cerastes_seq_len(longs()) == 2);
}
