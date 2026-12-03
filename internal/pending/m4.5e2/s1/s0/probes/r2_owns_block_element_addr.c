#include <cerastes.h>
#include <stdlib.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && cerastes_owns_block(&p[1]))
{
  (void)p;
  return 0;
}
