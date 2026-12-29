#ifndef NX_H
#define NX_H
#include <cerastes.h>
int pick(int (*q)(const char*))
    CERASTES_ENSURES(r, r == 1)
{
  return 1;
}
int pick(int (*q)(const char*) noexcept)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
#endif
