// expect: verified
// expect: native-ok
// mode: c++20
// Pins: M5b's question 1605 (records 0044 item 6 and 0063 item 14): an element of a braced temporary is a constant in a `case` label, 5 here
// Pre-registered from records 0044 item 6 and 0063 item 14 before the test's first run: verifies
#include <cerastes.h>

struct T {
  int a[2];
};

int f(int x)
    CERASTES_REQUIRES(x == 5)
    CERASTES_ENSURES(r, r == 1)
{
  switch (x) {
    case T{{4, 5}}.a[1]:
      return 1;
    default:
      return 0;
  }
}
