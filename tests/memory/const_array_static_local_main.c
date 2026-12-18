// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: main's own static const local: held from program_start like every group; main's loop reads it at a variable index under an invariant
// Pre-registered from record 0075 item 11 (b) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int main(void)
{
  static const int T[3] = {2, 4, 6};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 0 <= s && s <= 6 * i)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    s += T[i];
    i += 1;
  }
  CERASTES_CHECK(s <= 18);
  return s - s;
}
