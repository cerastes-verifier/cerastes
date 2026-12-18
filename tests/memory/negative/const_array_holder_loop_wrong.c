// expect: error invariant-preserved @ L15
// mode: c23, c++20
// twin: tests/memory/const_array_holder_loop.c
// Pins: the loop invariant s <= 3 * j fails to be preserved (K[2] is 4)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int K[4] = {3, 1, 4, 1};

int sum(void)
    CERASTES_ENSURES(r, 0 <= r && r <= 16)
{
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= 4 && K[0] == 3 && 0 <= s && s <= 3 * j)  // <- here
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
  (void)t;
  return 0;
}
