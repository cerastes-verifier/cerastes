// expect: error check @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_beside_mutable.c
// Pins: K's value after the loop that writes the other array is still the initializer's: claimed 4 fails the check
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: check at the marked line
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
  CERASTES_CHECK(K[2] == 4);  // <- here
  return x - x;
}
