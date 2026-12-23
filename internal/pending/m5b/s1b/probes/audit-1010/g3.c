#include <cerastes.h>
int real;
int f(int x) CERASTES_REQUIRES(x == 1) CERASTES_ENSURES(1)
{
  CERASTES_GHOST(extern int real; int b = 0;)
  return x;
}
