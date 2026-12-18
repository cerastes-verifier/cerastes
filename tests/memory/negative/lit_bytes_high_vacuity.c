// expect: error check @ L12
// mode: c23, c++20
// twin: tests/memory/lit_bytes_high.c
// Pins: vacuity of the high-byte literal's rows: CERASTES_CHECK(false) after the reads fails
// Pre-registered from record 0075 items 8 and 9 (S61 (b) s61_b_highbyte_vacuity_fail) (Part C1), before any run: check at the marked line
#include <cerastes.h>
#include <stddef.h>
int accent(void)
{
  int c = ("\xc3\xa9" "ca" "\x66\xe9")[1];
  CERASTES_CHECK(c == -87);
  CERASTES_CHECK(false);  // <- here
  return c;
}
