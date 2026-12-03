#include <cerastes.h>
#include <stddef.h>

int f(int *p)
    CERASTES_REQUIRES(cerastes_owns_range(p, 3) && p + 1 != p)
{
  (void)p;
  return 0;
}
