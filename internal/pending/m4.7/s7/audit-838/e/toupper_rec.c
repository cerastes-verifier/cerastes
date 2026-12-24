#include <cerastes.h>
int toupper(int x)
    CERASTES_REQUIRES(0 <= x && x <= 1000)
    CERASTES_ENSURES(r, r == x)
    CERASTES_DECREASES(x)
{
  if (x == 0)
  {
    return 0;
  }
  return toupper(x - 1) + 1;
}
int main(void)
{
  int v = toupper(97);
  CERASTES_CHECK(v == 97);
  return v == 97 ? 0 : 1;
}
