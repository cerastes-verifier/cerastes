#include <cerastes.h>
int f(int x) CERASTES_REQUIRES(x == 1) CERASTES_ENSURES(1)
{
  int a = x;
  CERASTES_GHOST(extern int a, b;)
  return x;
}
