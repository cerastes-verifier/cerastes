#include <cerastes.h>
static int g = 0;
int ffsll(long long x)
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return 1;
}
int main(void)
{
  g = 0;
  (void)ffsll(65LL);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}
