#include <cerastes.h>
#include <string>
#define ABS(a) ((a) < 0 ? -(a) : (a))
int f(int x)
    CERASTES_REQUIRES(x > -100)
    CERASTES_ENSURES(r, r >= 0)
{
  int exit = x;
  return ABS(exit);
}
