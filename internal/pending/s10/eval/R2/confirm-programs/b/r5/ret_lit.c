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
struct T mk(int *c)
    CERASTES_REQUIRES(cerastes_owns(*c) && *c == 0)
    CERASTES_ENSURES(r, cerastes_owns(*c) && r.b == 1)
{
  return (struct T){((struct S){bump(c)}).v, *c};
}
int main(void)
{
  int x = 0;
  struct T t = mk(&x);
  return t.b - 1;
}
