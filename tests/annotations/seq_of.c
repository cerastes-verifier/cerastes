// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 items 2 and 4 (`cerastes_seq_of(T, e_1, ..., e_n)`): the length, each element by `_at`, and the equality with a concatenation of shorter `_of`s
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
    CERASTES_ENSURES(r, cerastes_seq_len(r) == 3 && cerastes_seq_at(r, 0) == 10 && cerastes_seq_at(r, 2) == 30)
{
  return cerastes_seq_of(int, 10, 20, 30);
}

void of_concrete(void)
{
  CERASTES_CHECK(cerastes_seq_len(cerastes_seq_of(int, 10, 20, 30)) == 3);
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 10, 20, 30), 0) == 10);
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 10, 20, 30), 1) == 20);
  CERASTES_CHECK(cerastes_seq_at(cerastes_seq_of(int, 10, 20, 30), 2) == 30);
  CERASTES_CHECK(cerastes_seq_of(int, 10, 20, 30) == cerastes_seq_concat(cerastes_seq_of(int, 10), cerastes_seq_of(int, 20, 30)));
  CERASTES_CHECK(cerastes_seq_len(tbl()) == 3);
}
