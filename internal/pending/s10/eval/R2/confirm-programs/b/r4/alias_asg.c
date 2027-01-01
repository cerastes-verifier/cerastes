#include <cerastes.h>
struct S { int v; };
struct L { int n; int v[3]; };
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
  int *p = &x;
  int *q = p;
  x = 5;
  int y = *(p + (*q = 0));
  CERASTES_CHECK(y == 0);
  return y;
}
