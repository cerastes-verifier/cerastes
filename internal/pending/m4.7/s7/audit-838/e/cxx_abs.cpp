#include <cerastes.h>
int abs(int x)
    CERASTES_ENSURES(r, r == 5)
{
  (void)x;
  return 5;
}
int main()
{
  int v = abs(-3);
  CERASTES_CHECK(v == 5);
  return v == 5 ? 0 : 1;
}
