// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0087 item 5: the loop over a string literal in `main` with no call that keeps a share
// Expected from record 0087 item 5 and table T-G, before this file's first run on the build
#include <cerastes.h>
#include <stddef.h>

int main(void)
{
  const char *s = "abc";
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (s[i] == 0) {
      break;
    }
    i++;
  }
  return 0;
}
