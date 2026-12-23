#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x == 1) CERASTES_ENSURES(1)
{
  CERASTES_GHOST(int a = x, b = x;)
  CERASTES_GHOST(b = a + 1;)
  CERASTES_CHECK(a == 1 && b == 2);
  return x;
}
