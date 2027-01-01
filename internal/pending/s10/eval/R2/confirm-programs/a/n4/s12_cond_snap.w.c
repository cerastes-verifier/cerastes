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
int one(void)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int main(void)
{
  int a = 0;
  int x = 0;
  int arr[2] = {0, 0};
  int t[2] = {0, 0};
  int y = x; int v = 10 * (a == 0 ? bump2(&arr[y], &x) : 0) + arr[0];
  CERASTES_CHECK(v == 10);
  return (v == 10) ? 0 : 1;
}
