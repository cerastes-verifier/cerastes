#include <cerastes.h>
#include <stddef.h>
int bump2(int *p, int *i)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(*i) && 0 <= *p && *p < 100 && 0 <= *i && *i < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(*i) && *p == cerastes_old(*p) + 1 && *i == cerastes_old(*i) + 1 && r == 1)
{
  *p = *p + 1;
  *i = *i + 1;
  return 1;
}
int fill0(int *p, int n, int *i)
    CERASTES_REQUIRES(n == 2 && cerastes_owns_range(p, n) && cerastes_owns(*i))
    CERASTES_ENSURES(r, cerastes_owns_range(p, n) && cerastes_owns(*i) && *i == 0 && r == 1)
{
  p[0] = 7;
  *i = 0;
  return 1;
}
int bump(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && 0 <= *p && *p < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && *p == cerastes_old(*p) + 1 && r == *p)
{
  *p = *p + 1;
  return *p;
}
int main(void)
{
  int a = 0;
  int x = 0;
  int arr[2] = {0, 0};
  int *ix = &x;
  int v = 10 * (a == 0 ? bump2(&arr[*ix], ix) : 0) + arr[0];
  CERASTES_CHECK(v == 10);
  return v - 10;
}
