// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: K[i] read in requires and ensures (the contract read's framing takes the held group; no __wf group) and K[0] in main's loop invariant; the holder's ensures restates the value
// Pre-registered from record 0075 item 11 (b) (a read of K[i] in a contract is the same read as code's) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 4 && T[i] > 0)
    CERASTES_ENSURES(r, r == T[i] && 1 <= r && r <= 4)
{
  return T[i];
}

int main(void)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && T[0] == 3 && 0 <= s && s <= 4 * j)
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += get(j);
    j += 1;
  }
  CERASTES_CHECK(s <= 16);
  return s - s;
}
