// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, "never a read-only object's group": a `static const` array of an exported function keeps its values across a declared-only function
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int g(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  static const int t[2] = {1, 2};
  static int n = 0;
  n = i;
  fire();
  CERASTES_CHECK(t[0] == 1);
  return n < t[i];
}
