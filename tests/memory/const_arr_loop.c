// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a loop over a `const` array of structures and over a matrix that also writes a mutable object through a pointer: the invariant carries the blocks' rows
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

static const struct P T[2] = {{1, 2}, {3, 4}};
static const int M[2][2] = {{5, 6}, {7, 8}};

int total(void)
    CERASTES_ENSURES(r, r == 6)
{
  int out = 0;
  int *p = &out;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && p == &out && out == (i == 0 ? 0 : i == 1 ? 1 : 4))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    *p = *p + T[i].x;
    CERASTES_CHECK(M[i][0] == 5 + 2 * i && M[i][1] == 6 + 2 * i && T[i].y == 2 + 2 * i);
    i = i + 1;
  }
  CERASTES_CHECK(T[0].x == 1 && M[1][1] == 8);
  return out + 2;
}

int main(void)
{
  return total() - 6 + (M[1][1] - 8);
}
