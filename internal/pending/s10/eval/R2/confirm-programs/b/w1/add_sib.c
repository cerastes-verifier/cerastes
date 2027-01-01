#include <cerastes.h>
struct S { int v; };
struct T { int a; int b; };
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int main(void)
{
  int x = 1;
  int y = x + ((struct S){bump(&x)}).v;
  CERASTES_CHECK(y == 3);
  return y - 3;
}
