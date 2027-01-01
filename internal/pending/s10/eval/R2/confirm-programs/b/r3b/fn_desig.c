#include <cerastes.h>
typedef int fn(int k)
    CERASTES_REQUIRES(0 <= k && k < 10)
    CERASTES_ENSURES(r, 0 <= r && r <= 20);
int one(int k)
    CERASTES_REQUIRES(0 <= k && k < 10)
    CERASTES_ENSURES(r, r == k)
{
  return k;
}
int dbl(int k)
    CERASTES_REQUIRES(0 <= k && k < 10)
    CERASTES_ENSURES(r, r == 2 * k)
{
  return 2 * k;
}
int main(void)
{
  fn *g = one;
  fn **pg = &g;
  int y = (*pg)((g = dbl, 3));
  return y < 0;
}
