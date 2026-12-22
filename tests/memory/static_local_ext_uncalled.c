// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a declared-only function that nothing calls is not read; an exported owner keeps its `static` local
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  CERASTES_CHECK(n == x);
  return n;
}
