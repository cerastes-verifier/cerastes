#include <cerastes.h>
struct S { int v; };
struct T { int a; int b; };
struct N { struct T t; int c; };
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int sub(struct T t)
    CERASTES_REQUIRES(0 <= t.a && t.a < 100 && 0 <= t.b && t.b < 100)
    CERASTES_ENSURES(r, r == t.a - t.b)
{
  return t.a - t.b;
}
int main(void)
{
  int x = 0;
  int a[2] = {((struct S){bump(&x)}).v, ((struct S){bump(&x)}).v};
  CERASTES_CHECK(a[0] == 1 && a[1] == 2);
  return a[1] - 2;
}
