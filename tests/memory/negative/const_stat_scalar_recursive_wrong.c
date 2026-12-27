// expect: error postcondition @ L17
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_recursive.c
// Pins: the recursion adds 7 at each level: the claim `r == 7 * n` is wrong at the base case
// Pre-registered from record 0078 item 4 (Part G1), before any run
#include <cerastes.h>
#include <stddef.h>

int f(int n)
    CERASTES_REQUIRES(0 <= n && n <= 3)
    CERASTES_ENSURES(r, r == 7 * n)
    CERASTES_DECREASES(n)
{
  static const int k = 7;
  const int *p = &k;
  if (n == 0) {
    return *p;  // <- here
  }
  int s = f(n - 1);
  return s + *p;
}

int main(void)
{
  return 0;
}
