// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: a `static const` structure in a recursive function: the block's share is held across the recursive call
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n <= 5)
    CERASTES_ENSURES(r, r == 3 * n)
    CERASTES_DECREASES(n)
{
  static const struct point step = {3, 4};
  const int *p = &step.x;
  if (n == 0) {
    return 0;
  }
  int s = walk(n - 1);
  return s + *p;
}

int main(void)
{
  int v = walk(4);
  CERASTES_CHECK(v == 12);
  return v - 12;
}
