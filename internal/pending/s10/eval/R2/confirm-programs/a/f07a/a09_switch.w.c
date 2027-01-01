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
  switch ((a != 0 || bump(p) > 0) + *q) {
    case 1: return 0;
    default: break;
  }
  CERASTES_CHECK(a == 1);
  return 1;
}
