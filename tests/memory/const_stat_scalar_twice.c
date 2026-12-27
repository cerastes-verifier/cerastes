// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a function with a `static const` block called twice: the share goes and comes back at each call
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int limit_of(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 50)
{
  static const int k = 50;
  const int *p = &k;
  return x + *p;
}

int main(void)
{
  int a = limit_of(1);
  int b = limit_of(2);
  CERASTES_CHECK(a == 51 && b == 52);
  (void)(a + b);
  return 0;
}
