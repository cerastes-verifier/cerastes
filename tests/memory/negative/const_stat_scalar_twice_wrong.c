// expect: error check @ L22
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_twice.c
// Pins: two calls of a function that reads its `static const` through a pointer give `x + 50`
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int limit_of(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + 50)
{
  static const int k = 50;
  const int *p = &k;
  return x + *p;
}

int main(void)
{
  int a = limit_of(1);
  int b = limit_of(2);
  CERASTES_CHECK(a == 51 && b == 51);  // <- here
  (void)(a + b);
  return 0;
}
