// expect: verified
// expect: native-ok
// mode: c++20
// Pins: record 0076 item 8: an owner in an unnamed namespace has internal linkage and is not escaped
#include <cerastes.h>

void fire()
    CERASTES_ENSURES(true);

namespace
{
int g(int x)
{
  static int n = 0;
  n = x;
  fire();
  CERASTES_CHECK(n == x);
  return n;
}
}

int main()
{
  return g(1);
}
