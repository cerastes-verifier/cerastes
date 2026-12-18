// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a global const int array (external linkage in C, internal in C++): read at a variable index in a holder, summed in main's loop under an invariant, read at a constant index, measured by sizeof; a folded read (C: rule E) and a memory read (C++) agree
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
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
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    s += get((size_t)i);
    i += 1;
  }
  CERASTES_CHECK(s <= 16);
  CERASTES_CHECK(K[2] == 4);
  CERASTES_CHECK(sizeof K / sizeof K[0] == 4);
  return s - s;
}
