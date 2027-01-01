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
  int s = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1 && 0 <= x && x <= 1 && a == 0 && 0 <= y && y <= 1 && 0 <= s && s <= 2 * i)
  CERASTES_DECREASES(1 - i)
  for (int i = 0; i < 1; i = i + 1) {
    s = (a != 0 || bump(p) > 0) + *q;
  }
  return 0 * s;
}
