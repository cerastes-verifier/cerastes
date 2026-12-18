// expect: error invariant-preserved @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_global_int.c
// Pins: the loop invariant s <= 3 * i is not preserved: get(i) may return 4 (the table's largest value): invariant-preserved at the invariant
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
const int K[4] = {3, 1, 4, 1};

int get(size_t i)
    CERASTES_REQUIRES(i < 4)
    CERASTES_ENSURES(r, 1 <= r && r <= 4)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 3 * i)  // <- here
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s += get((size_t)i);
    i += 1;
  }
  CERASTES_CHECK(s <= 16);
  CERASTES_CHECK(K[2] == 4);
  return s - s;
}
