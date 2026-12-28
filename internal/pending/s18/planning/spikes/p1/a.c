#include "g.h"
#define N 3
#include "h.h"
int cap(void)
{
  return 3;
}
int use(void)
    CERASTES_ENSURES(r, r == 3)
{
  return cap();
}
