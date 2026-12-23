// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a caller of a declared-only function carries the atoms that function holds, although it does not name the owner; two calls in two statements
#include <cerastes.h>

int peek(void)
    CERASTES_ENSURES(true);

int g(int x)
{
  static int n = 0;
  n = x;
  return n < 0;
}

int use(void)
{
  int a = peek();
  int b = peek();
  return a < b;
}
