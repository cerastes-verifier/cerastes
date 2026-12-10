// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0074 item 3: a sequence expression in a loop invariant (preserved by the loop, rows held)
// Pre-registered from record 0074 (Part A), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE cerastes_seq(int) tbl(void)
{
  return cerastes_seq_of(int, 5, 6, 7);
}

int run(void)
    CERASTES_ENSURES(r, r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && cerastes_seq_len(tbl()) == 3 && cerastes_seq_at(tbl(), 2) == 7)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  return i;
}
