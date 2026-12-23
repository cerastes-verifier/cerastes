// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8: a `static` array of a function that is not escaped keeps its value across a declared-only function
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

static int owner(int x)
{
  static int a[2] = {0, 0};
  a[1] = x;
  fire();
  CERASTES_CHECK(a[1] == x);
  return a[1];
}

int main(void)
{
  return owner(1);
}
