#include <cerastes.h>
int fegetround(void)
    CERASTES_ENSURES(r, r == 7)
{
  return 7;
}
int main(void)
{
  int v = fegetround();
  CERASTES_CHECK(v == 7);
  return v == 7 ? 0 : 1;
}
