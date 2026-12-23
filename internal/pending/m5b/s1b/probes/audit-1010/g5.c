#include <cerastes.h>
int lem(void);
CERASTES_GHOST(int lem(void), lem2(void);)
int f(int x) CERASTES_ENSURES(1)
{
  return x;
}
