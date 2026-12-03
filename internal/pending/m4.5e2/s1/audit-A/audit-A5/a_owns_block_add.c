#include <cerastes.h>
int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p + 1))
    CERASTES_ENSURES(r, cerastes_owns_block(p + 1))
{
  return 0;
}
