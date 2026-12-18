// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a local const array read at a variable index under a bound: the bound row is the array's length, the cells the initializer's
// Pre-registered from record 0075 item 11 (a) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
int pick(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, 1 <= r && r <= 3)
{
  const int a[3] = {1, 2, 3};
  return a[i];
}

int main(void)
{
  int v = pick(2);
  CERASTES_CHECK(1 <= v && v <= 3);
  (void)v;
  return 0;
}
