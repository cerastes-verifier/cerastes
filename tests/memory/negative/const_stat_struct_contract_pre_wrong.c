// expect: error precondition @ L33
// mode: c23, c++20
// twin: tests/memory/const_stat_struct_contract.c
// Pins: a `requires` reads `P.x`: 4 is more than it
// Pre-registered from record 0078 item 5 (Part G2), before any run of the file
#include <cerastes.h>
#include <stddef.h>

struct point {
  int x;
  int y;
};

static const struct point P = {3, 4};

int bounded(int i)
    CERASTES_REQUIRES(0 <= i && i <= P.x)
    CERASTES_ENSURES(r, r == P.x - i)
{
  return P.x - i;
}

int main(void)
{
  int s = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= P.x && P.x == 3 && P.y == 4 && s == 4 * i)
  CERASTES_DECREASES(3 - i)
  while (i < P.x) {
    s += P.y;
    i++;
  }
  int b = bounded(4);  // <- here
  CERASTES_CHECK(s == 12 && b == 2);
  return s + b - 14;
}
