// H05: an array compound literal's list and a structure's initializer, the call hidden in a nested literal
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
  int x = 0;
  struct T t = {((struct S){bump(&x)}).v, x};
  CERASTES_CHECK(t.a == 1 && t.b == 1);
  int *q = (int[]){((struct S){bump(&x)}).v, x};
  CERASTES_CHECK(q[0] == 2 && q[1] == 2);
  return t.a + t.b + q[0] + q[1] - 6;
}
