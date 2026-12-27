// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `static const` local with its address taken in a recursive function: the block's share is held across the recursive call
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == 7 * (n + 1))
    CERASTES_DECREASES(n)
{
  static const int k = 7;
  const int *p = &k;
  if (n == 0) {
    return *p;
  }
  int s = f(n - 1);
  return s + *p;
}

int main(void)
{
  int v = f(3);
  CERASTES_CHECK(v == 28);
  (void)v;
  return 0;
}
