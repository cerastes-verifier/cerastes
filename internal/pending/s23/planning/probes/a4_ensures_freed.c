#include <cerastes.h>
#include <stdlib.h>
void drop(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
    CERASTES_ENSURES(p != NULL)
{
  free(p);
}
