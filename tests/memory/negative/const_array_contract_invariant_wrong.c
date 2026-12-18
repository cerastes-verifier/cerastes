// expect: error invariant-entry @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_contract.c
// Pins: the loop invariant T[0] == 4 does not hold on entry (T[0] is 3): invariant-entry at the invariant
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: invariant-entry at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int T[4] = {3, 1, 4, 1};

int get(int i)
    CERASTES_REQUIRES(0 <= i && i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return T[i];
}

int main(void)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && T[0] == 4 && 0 <= s && s <= 4 * j)  // <- here
  CERASTES_DECREASES(4 - j)
  while (j < 4) {
    s += get(j);
    j += 1;
  }
  return s - s;
}
