// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 2 and 5 (`cerastes_seq_take(s, n)`): the row `0 <= n <= len(s)` holds under a stated bound, at both boundaries (0 and the whole)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool take_facts(cerastes_seq(int) s, size_t n)
    CERASTES_REQUIRES(0 < n && n <= cerastes_seq_len(s))
    CERASTES_ENSURES(r, r)
{
  return cerastes_seq_len(cerastes_seq_take(s, n)) <= cerastes_seq_len(s) && cerastes_seq_at(cerastes_seq_take(s, n), 0) == cerastes_seq_at(s, 0);
}

void take_boundaries(void)
{
  CERASTES_CHECK(cerastes_seq_take(cerastes_seq_of(int, 1, 2, 3), 0) == cerastes_seq_empty(int));
  CERASTES_CHECK(cerastes_seq_take(cerastes_seq_of(int, 1, 2, 3), 2) == cerastes_seq_of(int, 1, 2));
  CERASTES_CHECK(cerastes_seq_take(cerastes_seq_of(int, 1, 2, 3), 3) == cerastes_seq_of(int, 1, 2, 3));
}
