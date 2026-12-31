#include <cerastes.h>
#include <stdlib.h>
int *drop_and_return(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(r, r == p)
{
  free(p);
  return NULL;
}
