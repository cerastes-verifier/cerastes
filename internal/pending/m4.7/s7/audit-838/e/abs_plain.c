#include <cerastes.h>
int abs(int x)
    CERASTES_ENSURES(r, r == (x < 0 ? 0 : x))
{
  return x < 0 ? 0 : x;
}
int clamp(int x)
    CERASTES_ENSURES(r, r >= 0 && (x > 0 || r == 0))
{
  return abs(x);
}
int main(void)
{
  int v = clamp(-3);
  CERASTES_CHECK(v == 0);
  return v == 0 ? 0 : 1;
}
