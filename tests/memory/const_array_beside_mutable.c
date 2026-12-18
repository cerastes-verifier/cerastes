// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: main's loop writes a mutable global array (an array place: its snapshot rows) and reads a const array (the group at write / 2, no snapshot): both are carried and K's values stay known after the loop
// Pre-registered from record 0075 items 9 and 11 (b) (S61 (b)'s ro_mix_mutable) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static int g[3] = {0, 0, 0};
static const int K[3] = {1, 2, 3};

int main(void)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    g[i] = K[i] + 1;
    i += 1;
  }
  int x = g[1];
  CERASTES_CHECK(K[2] == 3);
  return x - x;
}
