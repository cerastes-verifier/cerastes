// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a recursive function that reads a literal at each depth: the call edge is a cycle; the atom is carried through the recursive call and the measure decreases
// Pre-registered from record 0075 item 9 (Part C1), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int count_a(int i)
    CERASTES_REQUIRES(0 <= i && i <= 3)
    CERASTES_DECREASES(3 - i)
    CERASTES_ENSURES(r, r == (i == 0 ? 2 : (i == 3 ? 0 : 1)))
{
  if (i == 3) {
    return 0;
  }
  int here = "aba"[i] == 'a' ? 1 : 0;
  return here + count_a(i + 1);
}
