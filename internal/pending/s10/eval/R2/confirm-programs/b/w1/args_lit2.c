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
int two(int a, struct T t)
    CERASTES_REQUIRES(0 <= a && a < 100 && 0 <= t.a && t.a < 100)
    CERASTES_ENSURES(r, r == a * 100 + t.a)
{
  return a * 100 + t.a;
}
int main(void)
{
  int x = 0;
  int y = two(x, (struct T){bump(&x), 0});
  CERASTES_CHECK(y == 1);
  return y - 1;
}
