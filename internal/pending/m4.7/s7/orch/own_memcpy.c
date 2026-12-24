#include <cerastes.h>
int memcpy(int x)
    CERASTES_ENSURES(r, r == x)
{
  return x;
}
