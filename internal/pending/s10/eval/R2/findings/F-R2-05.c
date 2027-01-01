// H04: an initializer list in C: the first element's call is inside a compound literal
#include <cerastes.h>
struct S { int v; };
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
  int a[2] = {((struct S){bump(&x)}).v, x};
  CERASTES_CHECK(a[0] == 1 && a[1] == 1);
  return a[0] + a[1] - 2;
}
