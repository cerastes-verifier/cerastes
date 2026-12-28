// expect: error postcondition @ L25
// mode: c23, c++20
// twin: tests/memory/const_arr_static_local.c
// Pins: a `static const` local table's sum claimed wrong in a recursive function
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int walk(int n)
    CERASTES_REQUIRES(0 <= n && n < 3)
    CERASTES_ENSURES(r, r == (n == 0 ? 3 : 100))
    CERASTES_DECREASES(n)
{
  static const struct P T[3] = {{1, 2}, {1, 2}, {1, 2}};
  int here = T[n].x + T[n].y;
  if (n == 0) {
    return here;
  }
  int below = walk(n - 1);
  return here + below;  // <- here
}

int main(void)
{
  return 0;
}
