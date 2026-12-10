// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 2 and 5 (`cerastes_seq_at(s, i)`): the row `0 <= i && i < len(s)` holds under a stated bound; the first and the last element of a concrete sequence
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int at_or(cerastes_seq(int) s, size_t i)
    CERASTES_REQUIRES(i < cerastes_seq_len(s))
    CERASTES_ENSURES(r, r == cerastes_seq_at(s, i))
{
  return cerastes_seq_at(s, i);
}

CERASTES_PURE int first(cerastes_seq(int) s)
    CERASTES_REQUIRES(0 < cerastes_seq_len(s))
{
  return cerastes_seq_at(s, 0);
}

void at_boundaries(void)
{
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), 0) == 1);
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 1, 2, 3), 2) == 3);
}
