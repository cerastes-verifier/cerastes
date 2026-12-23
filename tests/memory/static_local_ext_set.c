// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, "a set": two exported functions reach one owner, and the declared-only function holds its `static` local once
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

static int count(int x)
{
  static int n = 0;
  n = x;
  return n;
}

int first(int x)
{
  return count(x);
}

int second(int x)
    CERASTES_REQUIRES(0 <= x)
{
  int a = count(x);
  fire();
  CERASTES_CHECK(0 <= x);
  return a;
}
