// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: the owner and every function that reaches it have internal linkage (`main` apart), so the declared-only function takes nothing
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

static int store(int x)
{
  static int n = 0;
  n = x;
  fire();
  CERASTES_CHECK(n == x);
  return n;
}

static int drive(int x)
{
  return store(x);
}

int main(void)
{
  return drive(1);
}
