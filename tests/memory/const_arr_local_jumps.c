// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: frozen local arrays of structures and rows declared inside a loop body that `continue`, `break` and `return` leave
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int scan(int stop)
    CERASTES_REQUIRES(0 <= stop && stop <= 4)
    CERASTES_ENSURES(r, r == (stop == 4 ? 3 : stop))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && i <= stop)
  CERASTES_DECREASES(4 - i)
  while (i < 4) {
    const struct P t[1] = {{i, stop}};
    const int m[1][2] = {{i, 1}};
    if (t[0].y == i) {
      return m[0][0];
    }
    if (m[0][0] == 3) {
      break;
    }
    i = i + 1;
    if (t[0].x == 2) {
      continue;
    }
    CERASTES_CHECK(m[0][0] != 2);
  }
  return i;
}

int main(void)
{
  int r = scan(4);
  CERASTES_CHECK(r == 3);
  return r - 3;
}
