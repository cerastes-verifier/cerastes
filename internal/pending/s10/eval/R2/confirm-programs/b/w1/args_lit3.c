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
int two(struct T t, struct T u)
    CERASTES_REQUIRES(0 <= t.a && t.a < 100 && 0 <= u.a && u.a < 100)
    CERASTES_ENSURES(r, r == t.a * 100 + u.a)
{
  return t.a * 100 + u.a;
}
int main(void)
{
  int x = 0;
  int y = two((struct T){bump(&x), 0}, (struct T){x, 0});
  CERASTES_CHECK(y == 101);
  return y - 101;
}
