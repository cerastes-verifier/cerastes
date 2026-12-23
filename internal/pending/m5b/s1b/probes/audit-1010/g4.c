#include <cerastes.h>
int real;
CERASTES_GHOST(extern int real, fresh;)
int f(int x) CERASTES_REQUIRES(cerastes_owns(real)) CERASTES_ENSURES(cerastes_owns(real))
{
  real = 1;
  return x;
}
