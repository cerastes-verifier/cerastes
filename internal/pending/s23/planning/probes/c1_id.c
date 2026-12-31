#include <cerastes.h>
#include <stddef.h>
const int *id(const int *p)
    CERASTES_ENSURES(r, r == p)
{
  return p;
}
