// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0085 item 3 A (question 2262): a helper that holds a global array by owns(ga) stores to its elements and keeps a member of a local
#include <cerastes.h>
#include <stddef.h>

struct P {
  int x;
  int y;
};

struct S {
  int n;
  int m;
};

struct P ga[3];

int f(void)
    CERASTES_REQUIRES(cerastes_owns(ga))
    CERASTES_ENSURES(cerastes_owns(ga))
{
  struct S s = {0, 7};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    ga[i].x = i;
    i = i + 1;
  }
  CERASTES_CHECK(s.m == 7);
  return s.n * 0;
}

int main(void)
{
  return f();
}
