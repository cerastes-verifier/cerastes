// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 7: a `static const` local structure with a `bool` array member and a structure array member, in a function and in a loop
// Pre-registered from record 0078 item 7 (Part A), before any run
#include <cerastes.h>
#include <stddef.h>

struct item {
  int x;
  int y;
};

struct box {
  bool on[2];
  struct item it[2];
};

int sum(void)
    CERASTES_ENSURES(r, r == 4)
{
  static const struct box B = {{true, false}, {{1, 2}, {3, 4}}};
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && s == (i == 0 ? 0 : i == 1 ? 1 : 4))
  CERASTES_DECREASES(2 - i)
  while (i < 2) {
    s = s + B.it[i].x;
    i = i + 1;
  }
  CERASTES_CHECK(B.on[0] && !B.on[1] && B.it[1].y == 4);
  return s;
}

int main(void)
{
  return sum() - 4;
}
