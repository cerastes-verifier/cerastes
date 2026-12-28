// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: `static const` local arrays of structures, rows and `bool` in a recursive function and in its callers
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n < 3)
    CERASTES_ENSURES(r, r == 3 * (n + 1))
    CERASTES_DECREASES(n)
{
  static const struct P T[3] = {{1, 2}, {1, 2}, {1, 2}};
  static const int M[2][2] = {{0, 0}, {0, 1}};
  static const bool B[1] = {true};
  int here = T[n].x + T[n].y + M[0][0] + (B[0] ? 0 : 1);
  if (n == 0) {
    return here;
  }
  int below = walk(n - 1);
  return here + below;
}

int main(void)
{
  int v = walk(2);
  CERASTES_CHECK(v == 9);
  return v - 9;
}
