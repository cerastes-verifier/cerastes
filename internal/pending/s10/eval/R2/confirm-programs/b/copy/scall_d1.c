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
int main(void)
{
  int x = 0;
  struct P d[2] = {{0, 0}, {0, 0}};
  struct P s[2] = {{10, 0}, {11, 0}};
  d[x] = s[((struct S){bump(&x)}).v];
  CERASTES_CHECK(d[1].a == 11);
  return d[1].a - 11;
}
