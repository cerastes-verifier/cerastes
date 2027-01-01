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
int two(int a, int b)
    CERASTES_REQUIRES(0 <= a && a < 100 && 0 <= b && b < 100)
    CERASTES_ENSURES(r, r == a * 100 + b)
{
  return a * 100 + b;
}
int main(void)
{
  int x = 0;
  int y = two(((struct S){bump(&x)}).v, x);
  CERASTES_CHECK(y == 101);
  return y - 101;
}
