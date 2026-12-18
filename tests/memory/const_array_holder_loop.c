// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a holder (not main) with a loop that reads K at a variable index under an invariant that also reads K[0]: the loop carries the held group; the function's ensures restates the bound
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {3, 1, 4, 1};

int sum(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 16)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && K[0] == 3 && 0 <= s && s <= 4 * j)
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += K[j];
    j += 1;
  }
  return s;
}

int main(void)
{
  int t = sum();
  CERASTES_CHECK(0 <= t && t <= 16);
  (void)t;
  return 0;
}
