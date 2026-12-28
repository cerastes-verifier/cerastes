#include "g.h"
#define N 4
#include "h.h"
int cap(void)
{
  return 4;
}
int use(void)
    CERASTES_ENSURES(r, r == 4)
{
  return cap();
}
