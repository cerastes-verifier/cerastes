#include <cerastes.h>
#include <stddef.h>
static int g = 0;
int step(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p) && cerastes_owns(g) && 0 <= *p && *p < 100 && 0 <= g && g < 100)
    CERASTES_ENSURES(r, cerastes_owns(*p) && cerastes_owns(g) && *p == cerastes_old(*p) + 1 && g == cerastes_old(g) + 1 && r == 1)
{
  *p = *p + 1;
  g = g + 1;
  return 1;
}
int main(void)
{
  int arr[2] = {0, 0};
  int v = 10 * (g == 0 ? step(&arr[g]) : 0) + arr[0];
  CERASTES_CHECK(v == 10);
  return v - 10;
}
