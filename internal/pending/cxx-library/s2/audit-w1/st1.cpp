#include <stdlib.h>
#include <cerastes.h>
int pick(int q)
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pick(long q)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int f(void)
    CERASTES_ENSURES(r, r == 1)
{
  decltype(abs(1L)) q = 0;
  return pick(q);
}
int main() { return f(); }
