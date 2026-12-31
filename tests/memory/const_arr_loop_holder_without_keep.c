// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: a loop over a `const` array in a function that is not `main`, with no call that keeps a share
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

static const int t[4] = {1, 2, 3, 4};

int f(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4 && 0 <= s && s <= 4 * i)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    if (t[i] == 3) {
      s += 1;
    }
    i++;
  }
  return s;
}
