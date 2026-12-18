// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6}: a read-only block held at write / 2 from program_start with its eight value rows; get(i) reads T[i] at a variable index under requires i < 8 and ensures 1 <= r <= 9; main checks 1 <= get(3) <= 9 (the C test of S61 (b)'s s61_b_table fixture, to enter as a viper-smoke test after the freeze)
// Pre-registered from record 0075 item 11 (b) (S61 (b) s61_b_table) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int T[8] = {3, 1, 4, 1, 5, 9, 2, 6};

int get(size_t i)
    CERASTES_REQUIRES(i < 8)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return T[i];
}

int main(void)
{
  int v = get(3);
  CERASTES_CHECK(1 <= v && v <= 9);
  (void)v;
  return 0;
}
