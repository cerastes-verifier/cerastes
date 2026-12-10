// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 4: a sequence parameter carries its element range as an implied `requires`: every element of a `S(signed char)` is in [-128, 127], of a `S(unsigned char)` in [0, 255], of a `S(char)` in [CHAR_MIN, CHAR_MAX]; the bounds are tight (the twins negative/seq_element_range_*.c)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes: each `ensures` is proved from the implied `requires` alone
#include <cerastes.h>
#include <limits.h>
#include <stddef.h>

CERASTES_PURE int signed_range(cerastes_seq(signed char) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_ENSURES(r, -128 <= r && r <= 127)
{
  return cerastes_seq_at(s, 0);
}

CERASTES_PURE int unsigned_range(cerastes_seq(unsigned char) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_ENSURES(r, 0 <= r && r <= 255)
{
  return cerastes_seq_at(s, 0);
}

CERASTES_PURE int plain_range(cerastes_seq(char) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
    CERASTES_ENSURES(r, CHAR_MIN <= r && r <= CHAR_MAX)
{
  return cerastes_seq_at(s, 0);
}
