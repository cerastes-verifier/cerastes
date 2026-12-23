// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, question 717: the owner has internal linkage and is not escaped, so the declared-only function does not take its `static` local
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

static int g(int x)
{
  static int n = 0;
  n = x;
  if (x > 0)
  {
    fire();
  }
  CERASTES_CHECK(n == x);
  return n < x;
}

int main(void)
{
  return g(1);
}
