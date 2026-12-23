// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0076 item 8, "`main` apart": a declared-only function does not take the `static` local of `main`
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int main(void)
{
  static int n = 0;
  n = 1;
  fire();
  CERASTES_CHECK(n == 1);
  return n;
}
