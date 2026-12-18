// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: sizeof K / sizeof K[0] of a global const array as a function result and a loop bound: a constant, no node, no holder
// Pre-registered from record 0075 item 11 (b) (measured by sizeof) (Part C2), before any run: verifies in both modes
#include <cerastes.h>
#include <stddef.h>
static const int K[5] = {1, 2, 3, 4, 5};

int count(void)
    CERASTES_ENSURES(r, r == 5)
{
  return (int)(sizeof K / sizeof K[0]);
}

int first(void)
    CERASTES_ENSURES(r, r == 1)
{
  return K[0];
}

int main(void)
{
  int n = count();
  int one = first();
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 5)
  CERASTES_DECREASES(5 - i)
  while (i < (int)(sizeof K / sizeof K[0])) {
    i += 1;
  }
  CERASTES_CHECK(n == 5 && i == 5 && one == 1);
  (void)n;
  (void)one;
  return i - i;
}
