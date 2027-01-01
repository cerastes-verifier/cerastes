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
  int *q = &x;
  int n = 0;
  CERASTES_INVARIANT(0 <= n && n <= 1 && 0 <= x && x <= 1 && a == 0 && 0 <= y && y <= 1)
  CERASTES_DECREASES(1 - n)
  while (n < 1 && (a != 0 || bump(p) > 0) + *q > 5) {
    n = n + 1;
  }
  return 0 * n;
}
