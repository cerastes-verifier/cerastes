// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3, rule B: a loop that writes p[i].x keeps p[1].y
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

int c(struct P *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 1 && p[1].y == 3)
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && r == 3)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i].x = 0;
    i = i + 1;
  }
  return p[1].y;
}
