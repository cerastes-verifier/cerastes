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
  int *q = (int[]){((struct S){bump(&x)}).v, x};
  CERASTES_CHECK(q[1] == 1);
  return q[1] - 1;
}
