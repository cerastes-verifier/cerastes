#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int main(void)
{
  int a = 0;
  int x = 0;
  int y = 0;
  int *p = &x;
  int *q = &y;
  int n = 0;
  while (n < 1 && (a != 0 || bump(p) > 0) + *q == 1)
    CERASTES_INVARIANT(0 <= n && n <= 1 && (n == 0 || x == 1) && (n == 1 || (x == 0 && y == 0)) && a == 0)
    CERASTES_DECREASES(1 - n)
  {
    n = n + 1;
  }
  CERASTES_CHECK(n == 1);
  return n - 1;
}
