// expect: error invariant-preserved @ L21
// mode: c23, c++20
// twin: tests/memory/const_array_loop_calls_holder.c
// Pins: the loop invariant s <= 4 * i is not preserved (get may return 9)
// Pre-registered from record 0075 items 9 and 11 (b) (Part C2), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
static const int K[3] = {1, 5, 9};

int get(size_t i)
    CERASTES_REQUIRES(i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 9)
{
  return K[i];
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 4 * i)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += get((size_t)i);
    i += 1;
  }
  return s - s;
}
