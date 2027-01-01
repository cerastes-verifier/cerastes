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
  int x = 0;
  int y = 0;
  int v = 10 * (x != 0 || bump(&x) > 0) + y;
  CERASTES_CHECK(v == 10);
  return v - 10;
}
