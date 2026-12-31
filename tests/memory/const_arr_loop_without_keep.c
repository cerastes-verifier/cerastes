// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: the loop over a `const` array in `main` with no call that keeps a share
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

static const int K[4] = {1, 2, 3, 4};

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (K[i] == 3) {
      s += 1;
    }
    i++;
  }
  return s - s;
}
