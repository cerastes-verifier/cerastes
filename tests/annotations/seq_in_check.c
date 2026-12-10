// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 3: `CERASTES_CHECK` over `==`, `_at`, `_take`, `_drop` of a `pure` function's value
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

void check_table(void)
{
  CERASTES_CHECK(cerastes_seq_take(tbl(), 2) == cerastes_seq_of(int, 5, 6));
  CERASTES_CHECK(cerastes_seq_drop(tbl(), 2) == cerastes_seq_of(int, 7));
  CERASTES_CHECK(cerastes_seq_at(tbl(), 1) == 6);
  CERASTES_CHECK(cerastes_seq_concat(cerastes_seq_take(tbl(), 1), cerastes_seq_drop(tbl(), 1)) == tbl());
}
