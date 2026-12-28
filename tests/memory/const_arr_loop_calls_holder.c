// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a loop in `main` calls a function that holds a `static const` array of structures, and reads the array itself: the loop keeps the block's share and its liveness share
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[3] = {{1, 2}, {3, 4}, {5, 6}};

static int at(int i)
    CERASTES_REQUIRES(0 <= i && i < 3)
    CERASTES_ENSURES(r, r == T[i].x)
{
  return T[i].x;
}

int main(void)
{
  int i = 0;
  int v = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && 1 <= T[0].x && T[0].x <= 1)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    v = at(i);
    CERASTES_CHECK(v == T[i].x);
    i = i + 1;
  }
  return v - v;
}
