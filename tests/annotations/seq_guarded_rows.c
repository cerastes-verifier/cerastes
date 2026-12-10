// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 5: the row of `_at` holds under the guard of `?:`, `&&` and `||` (the row stands where the operation stands)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int first_or_zero(cerastes_seq(int) s)
{
  return cerastes_seq_len(s) > 0 ? cerastes_seq_at(s, 0) : 0;
}

CERASTES_PURE bool positive_at(cerastes_seq(int) s, size_t i)
{
  return i < cerastes_seq_len(s) && cerastes_seq_at(s, i) > 0;
}

CERASTES_PURE bool outside_or_zero(cerastes_seq(int) s, size_t i)
{
  return cerastes_seq_len(s) <= i || cerastes_seq_at(s, i) == 0;
}

void use_guarded(void)
{
  CERASTES_CHECK(first_or_zero(cerastes_seq_empty(int)) == 0);
  CERASTES_CHECK(!positive_at(cerastes_seq_empty(int), 0));
  CERASTES_CHECK(outside_or_zero(cerastes_seq_empty(int), 0));
}
