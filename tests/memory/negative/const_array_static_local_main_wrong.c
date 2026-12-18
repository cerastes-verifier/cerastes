// expect: error invariant-preserved @ L13
// mode: c23, c++20
// twin: tests/memory/const_array_static_local_main.c
// Pins: the invariant s <= 5 * i fails to be preserved (T[2] is 6)
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  static const int T[3] = {2, 4, 6};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 5 * i)  // <- here
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += T[i];
    i += 1;
  }
  return s - s;
}
