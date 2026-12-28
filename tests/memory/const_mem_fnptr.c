// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: `int (*const cb)(int)`: a `const` function-pointer member, called and compared
// Pre-registered from record 0078 item 10 (Part M), before any run: verified in both modes
#include <cerastes.h>
#include <stddef.h>
#include <limits.h>

static int inc(int x)
    CERASTES_ENSURES(r, x == INT_MAX || r == x + 1)
{
  return x < INT_MAX ? x + 1 : x;
}

struct ops {
  int (*const cb)(int);
  int k;
};

int main(void)
{
  struct ops a = {inc, 0};
  int r = a.cb(1);
  a.k = 7;
  CERASTES_CHECK(a.cb == inc && a.k == 7);
  if (a.cb != inc || a.k != 7 || r != 2) {
    return 1;
  }
  return 0;  // end
}
