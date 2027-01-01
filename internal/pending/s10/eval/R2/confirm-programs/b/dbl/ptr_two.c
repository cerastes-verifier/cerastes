#include <cerastes.h>
struct S { int v; };
struct P { int a; int b; };
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int sum(struct P q)
    CERASTES_REQUIRES(0 <= q.a && q.a < 100 && 0 <= q.b && q.b < 100)
    CERASTES_ENSURES(r, r == q.a + q.b)
{
  return q.a + q.b;
}
struct P mk(void)
    CERASTES_ENSURES(r, r.a == 7 && r.b == 8)
{
  struct P q = {7, 8};
  return q;
}
int main(void)
{
  int x = 0;
  struct P arr[4] = {{1, 1}, {2, 2}, {3, 3}, {4, 4}};
  struct P *pp = arr;
  int y = sum(*(pp + ((struct S){bump(&x)}).v));
  CERASTES_CHECK(x == 2);
  return y - 4;
}
