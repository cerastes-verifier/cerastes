// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the declared-only function and the owner each hold the `static` local; in separate statements the calls are ordered
#include <cerastes.h>

int fire(void)
    CERASTES_ENSURES(r, r == 0);

int g(int x)
{
  static int n = 0;
  n = x;
  return n < 0;
}

int use(int x)
{
  int a = fire();
  int b = g(x);
  int c = fire();
  return a < b && c == 0;
}
