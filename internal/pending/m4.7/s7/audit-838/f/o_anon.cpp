#include <cerastes.h>
static int puts(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
int main()
{
  int v = puts(2);
  CERASTES_CHECK(v == 2);
  return v == 2 ? 0 : 1;
}
